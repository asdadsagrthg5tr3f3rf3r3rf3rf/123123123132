#include "skeet/menu/enemy_esp_preview_3d.hpp"
#include "skeet/menu/preview_layout.hpp"
#include "skeet/effects/model_render.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/render/backend_container.hpp"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <numbers>
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace skeet::ui {
namespace {

constexpr std::uint32_t kPreviewTextureKey = 0x50525633u; // "PRV3"

bool preview_diag_enabled() noexcept {
    static const bool enabled = [] {
        char value[8]{};
        const DWORD len = GetEnvironmentVariableA("SKEET_PREVIEW_DIAG_LOG", value, sizeof value);
        return len > 0 && value[0] != '0';
    }();
    return enabled;
}

void preview_diag_log(const char* line) noexcept {
    if (preview_diag_enabled()) {
        OutputDebugStringA(line);
        OutputDebugStringA("\n");
    }
}

template <class T> T read_at(const void* base, std::size_t offset) noexcept {
    T value{};
    std::memcpy(&value, static_cast<const std::byte*>(base) + offset, sizeof value);
    return value;
}

template <class T> void write_at(void* base, std::size_t offset, const T& value) noexcept {
    std::memcpy(static_cast<std::byte*>(base) + offset, &value, sizeof value);
}

#if defined(_M_IX86) || defined(__i386__)
using MergedMdlCtorFn = void(__thiscall*)(void*);
using MergedMdlDtorFn = void(__thiscall*)(void*);
using MergedMdlSetNameFn = void(__thiscall*)(void*, const char*, void*, void*);
using MergedMdlSetMergedFn = std::uint16_t(__thiscall*)(void*, const char*, void*, void*, bool);
using CmdLSetUpBonesFn = void(__thiscall*)(void*, const Matrix3x4*, std::int32_t, Matrix3x4*,
                                           const float*, const void*, std::int32_t);
#else
using MergedMdlCtorFn = void (*)(void*);
using MergedMdlDtorFn = void (*)(void*);
using MergedMdlSetNameFn = void (*)(void*, const char*, void*, void*);
using MergedMdlSetMergedFn = std::uint16_t (*)(void*, const char*, void*, void*, bool);
using CmdLSetUpBonesFn = void (*)(void*, const Matrix3x4*, std::int32_t, Matrix3x4*, const float*,
                                  const void*, std::int32_t);
#endif

struct VMatrix {
    float m[4][4]{};
};

VMatrix multiply_vmatrix(const VMatrix& a, const VMatrix& b) noexcept {
    VMatrix out{};
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            out.m[r][c] = a.m[r][0] * b.m[0][c] + a.m[r][1] * b.m[1][c] +
                          a.m[r][2] * b.m[2][c] + a.m[r][3] * b.m[3][c];
    return out;
}

Matrix3x4 make_root_matrix(float yaw_degrees, float scale, float offset_z) noexcept {
    const float rad = yaw_degrees * (std::numbers::pi_v<float> / 180.0f);
    const float c = std::cos(rad) * scale;
    const float s = std::sin(rad) * scale;
    return {{{c, -s, 0.0f, 0.0f}, {s, c, 0.0f, 0.0f}, {0.0f, 0.0f, scale, offset_z}}};
}

RageVector transform_point(const Matrix3x4& m, const RageVector& p) noexcept {
    return {m.rows[0][0] * p[0] + m.rows[0][1] * p[1] + m.rows[0][2] * p[2] + m.rows[0][3],
            m.rows[1][0] * p[0] + m.rows[1][1] * p[1] + m.rows[1][2] * p[2] + m.rows[1][3],
            m.rows[2][0] * p[0] + m.rows[2][1] * p[1] + m.rows[2][2] * p[2] + m.rows[2][3]};
}

std::string current_agent(const EnemyEspPreviewEngine& bindings) {
    constexpr auto fallback = "models/player/custom_player/legacy/tm_phoenix.mdl";
    if (!bindings.local_player || !*bindings.local_player || !bindings.model_info) return fallback;
    auto* player = static_cast<std::byte*>(*bindings.local_player);
    const auto* model = engine::invoke<const void*>(player + 4, 8);
    if (!model) return fallback;
    const auto* path = engine::invoke<const char*>(bindings.model_info, 3, model);
    if (!path) return fallback;
    std::string name(path);
    std::replace(name.begin(),name.end(),'\\','/');
    if (!name.starts_with("models/player/") || !name.ends_with(".mdl") ||
        name.find("..") != std::string::npos || name.size() > 255) return fallback;
    return name;
}

double steady_seconds() noexcept {
    using namespace std::chrono;
    return duration<double>(steady_clock::now().time_since_epoch()).count();
}

void set_studio_lighting(void* studio_renderer, const RageVector& cam_origin) {
    // Source Engine camera axes: eye at +X looking toward -X, right=+Y, up=+Z.
    const std::array<float, 3> eye{cam_origin[0], cam_origin[1], cam_origin[2]};
    const std::array<float, 3> right{0.0f, 1.0f, 0.0f};
    const std::array<float, 3> up{0.0f, 0.0f, 1.0f};
    const std::array<float, 3> forward{-1.0f, 0.0f, 0.0f};
    engine::invoke<void>(studio_renderer, 23, eye.data(), right.data(), up.data(), forward.data());

    // Clean 3-point studio ambient cube (6 Vector4D faces: +X, -X, +Y, -Y, +Z, -Z).
    // IStudioRender slot 21 takes const Vector4D[6] (96 bytes).
    const std::array<std::array<float, 4>, 6> ambient{{
        {0.92f, 0.94f, 0.98f, 1.0f}, // +X front key light (camera side)
        {0.28f, 0.30f, 0.36f, 1.0f}, // -X back rim fill
        {0.68f, 0.70f, 0.76f, 1.0f}, // +Y right fill
        {0.42f, 0.44f, 0.50f, 1.0f}, // -Y left fill
        {0.85f, 0.87f, 0.92f, 1.0f}, // +Z top light
        {0.22f, 0.23f, 0.26f, 1.0f}, // -Z bottom bounce
    }};
    engine::invoke<void>(studio_renderer, 21, ambient.data());
    engine::invoke<void>(studio_renderer, 22, std::int32_t(0), static_cast<const void*>(nullptr));
}

struct MdlCacheLock {
    void* cache = nullptr;
    explicit MdlCacheLock(void* model_cache) : cache(model_cache) {
        if (cache)
            engine::invoke<void>(cache, 33); // IMDLCache::BeginLock
    }
    ~MdlCacheLock() {
        if (cache)
            engine::invoke<void>(cache, 34); // IMDLCache::EndLock
    }
};

void override_studio_material(void* studio_renderer, void* material) {
    engine::invoke<void>(studio_renderer, 33, material, std::int32_t(0), std::int32_t(-1));
}

struct ScopedMaterialVarFlags {
    void* material = nullptr;
    bool had_ignorez = false;
    bool had_wireframe = false;
    bool clear_wireframe = false;

    ScopedMaterialVarFlags(void* mat, bool also_clear_wireframe)
        : material(mat), clear_wireframe(also_clear_wireframe) {
        if (!material)
            return;
        // CMaterial::GetMaterialVarFlag is vt[30], SetMaterialVarFlag is vt[29].
        had_ignorez = engine::invoke<bool>(material, 30, std::int32_t(0x8000));
        if (had_ignorez)
            engine::invoke<void>(material, 29, std::int32_t(0x8000), false);
        if (clear_wireframe) {
            had_wireframe = engine::invoke<bool>(material, 30, std::int32_t(0x4000));
            if (had_wireframe)
                engine::invoke<void>(material, 29, std::int32_t(0x4000), false);
        }
    }
    ~ScopedMaterialVarFlags() {
        if (!material)
            return;
        if (had_ignorez)
            engine::invoke<void>(material, 29, std::int32_t(0x8000), true);
        if (clear_wireframe && had_wireframe)
            engine::invoke<void>(material, 29, std::int32_t(0x4000), true);
    }
};

} // namespace

EnemyEspPreview3D::~EnemyEspPreview3D() {
    shutdown();
}

void EnemyEspPreview3D::shutdown(RendererContainer* renderer) noexcept {
    if (renderer && texture_slot_ != UINT32_MAX) {
        if (auto* backend = renderer->backend_if_alive())
            backend->update_external_texture(texture_slot_, 0, 0, nullptr);
    }
    if (mdl_constructed_ && functions_.dtor) {
        reinterpret_cast<MergedMdlDtorFn>(functions_.dtor)(merged_mdl_.data());
        mdl_constructed_ = false;
        mdl_loaded_ = false;
    }
    if (render_target_) {
        engine::invoke<void>(render_target_, 11); // ITexture::DecrementReferenceCount
        render_target_ = nullptr;
    }
    texture_slot_ = UINT32_MAX;
    agent_.clear();
    init_failed_ = weapon_loaded_ = has_start_time_ = false;
    warmup_frames_ = 0;
    next_agent_check_ = 0;
}

bool EnemyEspPreview3D::resolve_client_functions(void* client_module) noexcept {
    if (!client_module)
        return false;
    const auto* base = static_cast<const std::byte*>(client_module);
    // Verify exact legacy CS:GO client.dll build before calling recovered RVAs.
    if (read_at<std::uint16_t>(base, 0) != 0x5A4Du ||
        read_at<std::uint32_t>(base, 0x3C) != 0x150u)
        return false;
    const auto* nt = base + 0x150;
    if (read_at<std::uint32_t>(nt, 0) != 0x4550u || read_at<std::uint16_t>(nt, 4) != 0x14Cu ||
        read_at<std::uint32_t>(nt, 8) != 0x65272025u ||
        read_at<std::uint32_t>(nt, 0x50) != 0x5509000u ||
        read_at<std::uint32_t>(nt, 0x58) != 0xFA635Fu)
        return false;

    static constexpr std::uint8_t kCtorPrologue[]{0x53, 0x8B, 0xD9, 0x56, 0x57, 0x8D, 0x4B, 0x04};
    static constexpr std::uint8_t kSetMdlNamePrologue[]{0x55, 0x8B, 0xEC, 0x8B, 0x55, 0x08, 0x56, 0x57};
    static constexpr std::uint8_t kSetMergedPrologue[]{0x55, 0x8B, 0xEC, 0x57, 0x8B, 0xF9, 0x8B, 0x0D};
    static constexpr std::uint8_t kSetUpBonesPrologue[]{0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF0, 0xB8, 0x18};
    if (std::memcmp(base + 0x9AE9A0u, kCtorPrologue, sizeof kCtorPrologue) != 0 ||
        std::memcmp(base + 0x9AEC30u, kSetMdlNamePrologue, sizeof kSetMdlNamePrologue) != 0 ||
        std::memcmp(base + 0x9AF480u, kSetMergedPrologue, sizeof kSetMergedPrologue) != 0 ||
        std::memcmp(base + 0x9AD370u, kSetUpBonesPrologue, sizeof kSetUpBonesPrologue) != 0)
        return false;

    auto* rw = static_cast<std::byte*>(client_module);
    functions_.ctor = rw + 0x9AE9A0u;
    functions_.dtor = rw + 0x9AEAD0u;
    functions_.set_mdl_name = rw + 0x9AEC30u;
    functions_.set_merged_mdl = rw + 0x9AF480u;
    functions_.setup_bones = rw + 0x9AD370u;
    return true;
}

bool EnemyEspPreview3D::ensure_render_target(void* material_system) {
    if (render_target_)
        return true;
    if (!material_system)
        return false;

    preview_diag_log("step=3_rt_find");
    // Check if already created from a previous session.
    // ITexture::IsError() is vtable slot 15 (slot 12 is SetTextureRegenerator).
    auto* existing = engine::invoke<void*>(material_system, 91, "__skeet_esp_preview_rt",
                                           "Other textures", false, std::int32_t(0));
    char buf[160]{};
    std::snprintf(buf, sizeof buf, "step=3b_rt_find_res existing=%p", existing);
    preview_diag_log(buf);
    if (existing && !engine::invoke<bool>(existing, 15)) {
        engine::invoke<void>(existing, 10); // IncrementReferenceCount
        render_target_ = existing;
        preview_diag_log("step=3c_rt_reused");
        return true;
    }

    preview_diag_log("step=4_rt_alloc_begin");
    // Temporarily allow render target allocation after game boot, then restore the exact byte.
    auto* disable_flag = static_cast<std::uint8_t*>(material_system) + 0x2C18u;
    const std::uint8_t saved_disable = *disable_flag;
    *disable_flag = 0;

    engine::invoke<void>(material_system, 94); // BeginRenderTargetAllocation
    preview_diag_log("step=4b_rt_create");
    // CreateNamedRenderTargetTextureEx:
    // sizeMode=0 (RT_SIZE_NO_CHANGE), format=12 (IMAGE_FORMAT_BGRA8888),
    // depth=1 (MATERIAL_RT_DEPTH_SEPARATE), textureFlags=0xC (CLAMPS|CLAMPT), rtFlags=0
    void* created = engine::invoke<void*>(material_system, 97, "__skeet_esp_preview_rt",
                                          rt_width_, rt_height_, std::int32_t(0),
                                          std::int32_t(12), std::int32_t(1), std::uint32_t(0xCu),
                                          std::uint32_t(0u));
    std::snprintf(buf, sizeof buf, "step=4c_rt_end created=%p", created);
    preview_diag_log(buf);
    engine::invoke<void>(material_system, 95); // EndRenderTargetAllocation
    *disable_flag = saved_disable;

    const bool is_err = !created || engine::invoke<bool>(created, 15);
    std::snprintf(buf, sizeof buf, "step=5_rt_done created=%p is_err=%d", created, int(is_err));
    preview_diag_log(buf);
    if (is_err)
        return false;
    render_target_ = created;
    return true;
}

bool EnemyEspPreview3D::select_idle_sequence(void* model_cache, bool lobby) noexcept {
    if (!model_cache || !mdl_constructed_)
        return false;
    const auto handle = read_at<std::uint16_t>(merged_mdl_.data(), animation_.handle);
    if (handle == 0xFFFFu)
        return false;
    // The staged loader already holds the model cache lock.
    const auto* studiohdr = static_cast<const std::byte*>(
        engine::invoke<void*>(model_cache, 14, std::uint32_t(handle)));
    if (!studiohdr)
        return false;
    const auto hdr_len = read_at<std::int32_t>(studiohdr, 0x4Cu);
    const auto seq_count = read_at<std::int32_t>(studiohdr, 0xBCu);
    const auto seq_offset = read_at<std::int32_t>(studiohdr, 0xC0u);
    if (hdr_len <= 0x100 || seq_count <= 0 || seq_count > 4096 || seq_offset <= 0 ||
        std::int64_t(seq_offset) + std::int64_t(seq_count) * 0xD4 > hdr_len)
        return false;

    std::int32_t best_seq = -1;
    int best_priority = -1;
    for (std::int32_t i = 0; i < seq_count; ++i) {
        const auto seq_pos = std::int64_t(seq_offset) + std::int64_t(i) * 0xD4;
        const auto* seq = studiohdr + seq_pos;
        const auto label_off = read_at<std::int32_t>(seq, 0x04u);
        const auto act_off = read_at<std::int32_t>(seq, 0x08u);
        const auto text_at = [&](int offset) -> std::string_view {
            if (offset <= 0 || seq_pos + offset >= hdr_len)
                return {};
            const auto* begin = reinterpret_cast<const char*>(seq + offset);
            const auto* end =
                static_cast<const char*>(std::memchr(begin, 0, hdr_len - seq_pos - offset));
            return end ? std::string_view(begin, std::size_t(end - begin)) : std::string_view{};
        };
        const int priority =
            preview_idle_priority(text_at(label_off), text_at(act_off), lobby, agent_);
        if (priority > best_priority) {
            best_priority = priority;
            best_seq = i;
        }
    }
    if (best_seq >= 0) {
        write_at<std::int32_t>(merged_mdl_.data(), animation_.sequence(), best_seq);
        // Keep CMDL's default 30 fps clock. A static bind pose can have a zero
        // sequence FPS and the playback flag differs between client builds.
        write_at<float>(merged_mdl_.data(), animation_.time(), 0.f);
        if (preview_diag_enabled()) {
            char diagnostic[160]{};
            std::snprintf(diagnostic,sizeof diagnostic,"preview root=%zu lobby=%d sequence=%d score=%d",
                          animation_.handle,int(lobby),best_seq,best_priority);
            preview_diag_log(diagnostic);
        }
    }
    return best_seq >= 0;
}

void EnemyEspPreview3D::warm_up(const EnemyEspPreviewEngine& engine) {
    // All model/cache calls stay on the menu's render thread. Spread cold
    // setup over separate frames, including before the Visuals tab opens.
    if (!init_failed_ && !weapon_loaded_ && ++warmup_frames_ >= 3)
        (void)ensure_initialized(engine);
}

bool EnemyEspPreview3D::ensure_initialized(const EnemyEspPreviewEngine& engine) {
    if (init_failed_)
        return false;
    if (!engine.client_module || !engine.material_system || !engine.studio_renderer ||
        !engine.model_cache)
        return false;
    const auto now = steady_seconds();
    if (now >= next_agent_check_) {
        next_agent_check_ = now + .25;
        auto path = current_agent(engine);
        if (path != agent_) {
            if (mdl_constructed_) {
                reinterpret_cast<MergedMdlDtorFn>(functions_.dtor)(merged_mdl_.data());
                mdl_constructed_ = mdl_loaded_ = weapon_loaded_ = false;
            }
            agent_ = std::move(path);
            has_start_time_ = false;
        }
    }
    if (weapon_loaded_)
        return true;
    if (!functions_.ctor) {
        if (!resolve_client_functions(engine.client_module))
            init_failed_ = true;
        return false;
    }
    if (!render_target_) {
        if (!ensure_render_target(engine.material_system))
            init_failed_ = true;
        return false;
    }
    if (!mdl_constructed_) {
        merged_mdl_.fill(std::byte{0});
        reinterpret_cast<MergedMdlCtorFn>(functions_.ctor)(merged_mdl_.data());
        mdl_constructed_ = true;
        animation_ = PreviewAnimation::from_constructor(merged_mdl_);
        if (!animation_.handle) {
            preview_diag_log("preview unsupported CMDL layout");
            init_failed_ = true;
        }
        return false;
    }
    MdlCacheLock cache_lock(engine.model_cache);
    auto* data = merged_mdl_.data();
    const auto merge = reinterpret_cast<MergedMdlSetMergedFn>(functions_.set_merged_mdl);
    if (!mdl_loaded_) {
        const auto set = reinterpret_cast<MergedMdlSetNameFn>(functions_.set_mdl_name);
        constexpr auto animation = "models/player/custom_player/uiplayer/animset_uiplayer.mdl";
        set(data, animation, nullptr, nullptr);
        if (select_idle_sequence(engine.model_cache, true)) {
            merge(data, agent_.c_str(), nullptr, nullptr, true);
        } else {
            // Some client installations have no separate menu animation set.
            set(data, agent_.c_str(), nullptr, nullptr);
            if (read_at<std::uint16_t>(data, animation_.handle) == 0xffffu) {
                init_failed_ = true;
                return false;
            }
            select_idle_sequence(engine.model_cache, false);
        }
        mdl_loaded_ = true;
        return false;
    }
    merge(data, "models/weapons/w_snip_ssg08.mdl", nullptr, nullptr, false);
    weapon_loaded_ = true;
    return false;
}

void* EnemyEspPreview3D::current_d3d_texture() const noexcept {
    if (!render_target_)
        return nullptr;
    // Verified in materialsystem.dll (CTexture+0x50) and shaderapidx9.dll (Texture_t+0x0C).
    auto* const* handles = read_at<void* const*>(render_target_, 0x50u);
    if (reinterpret_cast<std::uintptr_t>(handles) < 0x10000u)
        return nullptr;
    void* first = handles[0];
    if (reinterpret_cast<std::uintptr_t>(first) < 0x10000u)
        return nullptr;
    void* d3d = read_at<void*>(first, 0x0Cu);
    if (reinterpret_cast<std::uintptr_t>(d3d) < 0x10000u)
        return nullptr;
    return d3d;
}

EnemyEspPreviewFrame EnemyEspPreview3D::render(const EnemyEspPreviewEngine& engine,
                                               RendererContainer& renderer, Rectangle viewport,
                                               Point screen, bool visible_tab,
                                               float user_yaw_offset,
                                               const esp::PlayerEspConfig& esp_config,
                                               const esp::OccludedModelColorGroup& model_config) {
    EnemyEspPreviewFrame out{};
    out.viewport = viewport;
    if (viewport.width < 16 || viewport.height < 16 || screen.x < 16 || screen.y < 16)
        return out;

    auto* backend = renderer.backend_if_alive();
    if (!backend || !ensure_initialized(engine)) return out;
    const double now = steady_seconds();
    if (!has_start_time_) {
        start_time_seconds_ = now;
        has_start_time_ = true;
    }
    const float elapsed = static_cast<float>(now - start_time_seconds_);
    out.animation_time = elapsed;

    // Advance the actual sequence. Only mouse input rotates the root.
    write_at<float>(merged_mdl_.data(), animation_.time(), elapsed); // m_RootMDL.m_flTime
    const float yaw = user_yaw_offset;
    out.facing_yaw = yaw;
    const Matrix3x4 root_to_world = make_root_matrix(yaw, 1.0f, 0.0f);

    // Camera positioned on +X looking at character center (0, 0, 35.5).
    const float cam_dist = std::max(152.f, 107.f * viewport.height / viewport.width);
    const float cam_z = 35.5f;
    out.camera_origin = {cam_dist, 0.0f, cam_z};

    const float aspect = float(viewport.width) / float(viewport.height);
    constexpr float fov_y_rad = 33.0f * (std::numbers::pi_v<float> / 180.0f);
    const float f = 1.0f / std::tan(fov_y_rad * 0.5f);
    constexpr float z_near = 4.0f;
    constexpr float z_far = 512.0f;

    VMatrix proj{};
    proj.m[0][0] = f / aspect;
    proj.m[1][1] = f;
    proj.m[2][2] = -z_far / (z_far - z_near);
    proj.m[2][3] = -(z_far * z_near) / (z_far - z_near);
    proj.m[3][2] = -1.0f;

    VMatrix view{};
    view.m[0][1] = 1.0f;
    view.m[1][2] = 1.0f;
    view.m[1][3] = -cam_z;
    view.m[2][0] = 1.0f;
    view.m[2][3] = -cam_dist;
    view.m[3][3] = 1.0f;

    static int logged_frames = 0;
    const bool log_this = logged_frames < 2;
    if (log_this)
        ++logged_frames;

    // Resolve chams material BEFORE BeginRender() so MaterialSystem::Lock()/CreateMaterial()
    // never runs while an IMatRenderContext is locked for drawing.
    const bool use_chams = visible_tab ? (model_config.enabled.value != 0)
                                       : (model_config.behind_wall.value != 0);
    void* prepared_chams_mat = nullptr;
    if (log_this)
        preview_diag_log("step=10_prep_mat");
    if (use_chams && engine.model_render && engine.model_render->solid_material) {
        const auto pass = engine.model_render->player_pass(false, false, false, false);
        prepared_chams_mat = engine.model_render->prepare_material(pass.material);
        if (!prepared_chams_mat && model_config.material.value != 6)
            prepared_chams_mat = engine.model_render->solid_material;
    }

    // Render 3D model into our offscreen ITexture render target.
    if (log_this)
        preview_diag_log("step=11_get_ctx");
    auto* context = engine::invoke<void*>(engine.material_system, 115); // GetRenderContext
    if (!context)
        return out;

    const auto saved_studio = effects::ModelRenderRuntime::save_state(engine.studio_renderer);
    if (log_this)
        preview_diag_log("step=12_begin_rt");
    engine::invoke<void>(context, 2);   // BeginRender
    engine::invoke<void>(context, 119); // PushRenderTargetAndViewport
    engine::invoke<void>(context, 6, render_target_);
    engine::invoke<void>(context, 40, std::int32_t(0), std::int32_t(0), rt_width_, rt_height_);
    if (log_this)
        preview_diag_log("step=13_clear");
    engine::invoke<void>(context, 79, std::uint8_t(12), std::uint8_t(12), std::uint8_t(12),
                         std::uint8_t(255)); // ClearColor4ub (matches window frame interior 0x0c0c0c)
    engine::invoke<void>(context, 12, true, true, false); // ClearBuffers(color, depth, stencil)
    engine::invoke<void>(context, 79, std::uint8_t(0), std::uint8_t(0), std::uint8_t(0),
                         std::uint8_t(0)); // Restore default ClearColor4ub

    if (log_this)
        preview_diag_log("step=14_matrices");
    // CMatRenderContext::LoadMatrix(const VMatrix&) is vt[26];
    // vt[25] is LoadMatrix(const matrix3x4_t&), which overwrites row 3 with (0,0,0,1).
    engine::invoke<void>(context, 22, std::int32_t(1)); // MATERIAL_PROJECTION
    engine::invoke<void>(context, 23);                  // PushMatrix
    engine::invoke<void>(context, 26, &proj);           // LoadMatrix(VMatrix)

    engine::invoke<void>(context, 22, std::int32_t(0)); // MATERIAL_VIEW
    engine::invoke<void>(context, 23);                  // PushMatrix
    engine::invoke<void>(context, 26, &view);           // LoadMatrix(VMatrix)

    engine::invoke<void>(context, 22, std::int32_t(2)); // MATERIAL_MODEL
    engine::invoke<void>(context, 23);                  // PushMatrix
    engine::invoke<void>(context, 33);                  // LoadIdentity

    if (log_this)
        preview_diag_log("step=15_lighting");
    set_studio_lighting(engine.studio_renderer, out.camera_origin);

    // Optional Glow pass (slightly expanded unlit shell behind the character).
    if (esp_config.glow.value && engine.model_render && engine.model_render->solid_material) {
        if (log_this)
            preview_diag_log("step=16a_draw_glow");
        ScopedMaterialVarFlags glow_flags(engine.model_render->solid_material, false);
        effects::ModelRenderRuntime::modulate(engine.studio_renderer, esp_config.glow_color.value);
        effects::ModelRenderRuntime::limit_alpha(engine.studio_renderer,
                                                 esp_config.glow_color.value);
        override_studio_material(engine.studio_renderer, engine.model_render->solid_material);
        const Matrix3x4 glow_mat = make_root_matrix(yaw, 1.035f, -1.2f);
        engine::invoke<void>(merged_mdl_.data(), 0, &glow_mat);
        override_studio_material(engine.studio_renderer, nullptr);
        effects::ModelRenderRuntime::restore_state(engine.studio_renderer, saved_studio);
        // Clear depth so main character draws cleanly on top of the glow shell.
        engine::invoke<void>(context, 12, false, true, false);
    }

    // Main character pass (either real textured agent or real in-game chams material).
    {
        if (log_this)
            preview_diag_log("step=16b_draw_main");
        void* override_mat = use_chams ? prepared_chams_mat : nullptr;
        ScopedMaterialVarFlags chams_flags(override_mat, true);
        if (override_mat)
            override_studio_material(engine.studio_renderer, override_mat);
        effects::ModelRenderRuntime::modulate(engine.studio_renderer, 0xffffffffu);
        engine::invoke<void>(engine.studio_renderer, 28, 1.f);
        engine::invoke<void>(merged_mdl_.data(), 0, &root_to_world);
        if (override_mat)
            override_studio_material(engine.studio_renderer, nullptr);
    }

    effects::ModelRenderRuntime::restore_state(engine.studio_renderer, saved_studio);

    if (log_this)
        preview_diag_log("step=17_end_render");
    engine::invoke<void>(context, 22, std::int32_t(2));
    engine::invoke<void>(context, 24);
    engine::invoke<void>(context, 22, std::int32_t(0));
    engine::invoke<void>(context, 24);
    engine::invoke<void>(context, 22, std::int32_t(1));
    engine::invoke<void>(context, 24);
    engine::invoke<void>(context, 120); // PopRenderTargetAndViewport
    engine::invoke<void>(context, 3);   // EndRender
    engine::invoke<void>(context, 1);   // Release

    // Bind/update D3D9 texture handle into RendererBackend without owning/releasing it.
    if (log_this) {
        auto* const* handles = read_at<void* const*>(render_target_, 0x50u);
        void* first = (reinterpret_cast<std::uintptr_t>(handles) >= 0x10000u) ? handles[0] : nullptr;
        char buf[160]{};
        std::snprintf(buf, sizeof buf, "step=18_d3d_tex rt=%p handles=%p first=%p", render_target_,
                      static_cast<const void*>(handles), first);
        preview_diag_log(buf);
    }
    auto* d3d_tex = static_cast<IDirect3DTexture9*>(current_d3d_texture());
    if (log_this) {
        char buf[96]{};
        std::snprintf(buf, sizeof buf, "step=18b_d3d_tex_res=%p", static_cast<const void*>(d3d_tex));
        preview_diag_log(buf);
    }
    if (!d3d_tex)
        return out;
    if (texture_slot_ == UINT32_MAX) {
        const auto existing_slot = backend->find_texture(kPreviewTextureKey);
        if (existing_slot >= 0) {
            texture_slot_ = static_cast<std::uint32_t>(existing_slot);
            backend->update_external_texture(texture_slot_, rt_width_, rt_height_, d3d_tex);
        } else {
            texture_slot_ =
                backend->create_external_texture(kPreviewTextureKey, rt_width_, rt_height_, d3d_tex);
        }
    } else {
        backend->update_external_texture(texture_slot_, rt_width_, rt_height_, d3d_tex);
    }

    out.texture_index = texture_slot_;
    out.texture_width = rt_width_;
    out.texture_height = rt_height_;

    // Build exact esp::Projection mapping 3D model world space -> panel screen pixels.
    VMatrix vp_to_screen{};
    vp_to_screen.m[0][0] = float(viewport.width) / float(screen.x);
    vp_to_screen.m[0][3] = (2.0f * float(viewport.x) + float(viewport.width)) / float(screen.x) - 1.0f;
    vp_to_screen.m[1][1] = float(viewport.height) / float(screen.y);
    vp_to_screen.m[1][3] = 1.0f - (2.0f * float(viewport.y) + float(viewport.height)) / float(screen.y);
    vp_to_screen.m[2][2] = 1.0f;
    vp_to_screen.m[3][3] = 1.0f;

    const VMatrix world_to_screen = multiply_vmatrix(vp_to_screen, multiply_vmatrix(proj, view));
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            out.projection.matrix[std::size_t(r * 4 + c)] = world_to_screen.m[r][c];
    out.projection.horizontal_scale = float(screen.x) * 0.5f;
    out.projection.vertical_scale = float(screen.y) * 0.5f;

    const auto default_pad_x = viewport.width / 4;
    const auto default_pad_y = viewport.height / 8;
    out.bounding_box = {viewport.x + default_pad_x, viewport.y + default_pad_y,
                        viewport.width - default_pad_x * 2, viewport.height - default_pad_y * 2};

    // Extract real 3D bone matrices & hitboxes for 1-to-1 Skeleton / Box / Aimbot Capsule / LoS.
    if (log_this)
        preview_diag_log("step=19_bones_start");
    const auto handle = read_at<std::uint16_t>(merged_mdl_.data(), animation_.handle);
    {
        MdlCacheLock cache_lock(engine.model_cache);
        const auto* studiohdr =
            handle != 0xFFFFu
                ? static_cast<const std::byte*>(
                      engine::invoke<void*>(engine.model_cache, 14, std::uint32_t(handle)))
                : nullptr;
        const auto hdr_len = studiohdr ? read_at<std::int32_t>(studiohdr, 0x4Cu) : 0;
        if (studiohdr && hdr_len > 0x100 && functions_.setup_bones) {
            const auto bone_count = std::clamp(read_at<std::int32_t>(studiohdr, 0x9Cu), 0, 128);
            const auto bone_off = read_at<std::int32_t>(studiohdr, 0xA0u);
            if (bone_count > 0 && bone_off > 0 &&
                std::int64_t(bone_off) + std::int64_t(bone_count) * 0xD8 <= hdr_len) {
                out.bone_transforms.resize(std::size_t(bone_count));
                out.skeleton_bones.resize(std::size_t(bone_count));
                const auto* pose_params =
                    reinterpret_cast<const float*>(merged_mdl_.data() + 0x6E8u);
                reinterpret_cast<CmdLSetUpBonesFn>(functions_.setup_bones)(
                    merged_mdl_.data() + 4, &root_to_world, bone_count, out.bone_transforms.data(),
                    pose_params, nullptr, 0);

                for (std::int32_t i = 0; i < bone_count; ++i) {
                    const auto* bone = studiohdr + bone_off + std::ptrdiff_t(i) * 0xD8;
                    const auto parent = read_at<std::int32_t>(bone, 0x04u);
                    const auto bflags = read_at<std::uint32_t>(bone, 0xA0u);
                    out.skeleton_bones[std::size_t(i)] = {
                        bflags, parent < 0 ? 0xFFFFFFFFu : std::uint32_t(parent)};
                }

                // Compute exact 2D bounding box + head/chest capsules from real studio hitboxes.
                std::int32_t min_x = viewport.x + viewport.width;
                std::int32_t min_y = viewport.y + viewport.height;
                std::int32_t max_x = viewport.x;
                std::int32_t max_y = viewport.y;
                bool any_projected = false;

                const auto set_off = read_at<std::int32_t>(studiohdr, 0xB0u);
                if (set_off > 0 && set_off + 12 <= hdr_len) {
                    const auto* set = studiohdr + set_off;
                    const auto box_count = std::clamp(read_at<std::int32_t>(set, 0x04u), 0, 32);
                    const auto box_off = read_at<std::int32_t>(set, 0x08u);
                    if (box_off > 0 &&
                        std::int64_t(set_off) + std::int64_t(box_off) +
                                std::int64_t(box_count) * 0x44 <=
                            hdr_len) {
                        for (std::int32_t i = 0; i < box_count; ++i) {
                            const auto* hb = set + box_off + std::ptrdiff_t(i) * 0x44;
                            const auto bone_idx = read_at<std::int32_t>(hb, 0x00u);
                            const auto group = read_at<std::int32_t>(hb, 0x04u);
                            if (bone_idx < 0 || bone_idx >= bone_count)
                                continue;
                            const auto bbmin = read_at<RageVector>(hb, 0x08u);
                            const auto bbmax = read_at<RageVector>(hb, 0x14u);
                            const float radius = read_at<float>(hb, 0x30u);
                            const auto& bm = out.bone_transforms[std::size_t(bone_idx)];
                            const RageVector p0 = transform_point(bm, bbmin);
                            const RageVector p1 = transform_point(bm, bbmax);
                            const float r = radius > 0.0f ? radius : 3.5f;

                            // Expand 2D box across capsule extrema.
                            for (const auto& pt : {p0, p1}) {
                                for (float dx : {-r, r})
                                    for (float dy : {-r, r})
                                        for (float dz : {-r, r}) {
                                            Point spt{};
                                            if (esp::project_point(
                                                    out.projection,
                                                    {pt[0] + dx, pt[1] + dy, pt[2] + dz}, spt)) {
                                                min_x = std::min(min_x, spt.x);
                                                min_y = std::min(min_y, spt.y);
                                                max_x = std::max(max_x, spt.x);
                                                max_y = std::max(max_y, spt.y);
                                                any_projected = true;
                                            }
                                        }
                            }

                            if (group == 1 && !out.has_head_capsule) {
                                out.head_capsule = {p0, p1, r};
                                out.has_head_capsule = true;
                                const float rad = yaw * (std::numbers::pi_v<float> / 180.0f);
                                const esp::Vector3 eye{(p0[0] + p1[0]) * 0.5f,
                                                       (p0[1] + p1[1]) * 0.5f,
                                                       (p0[2] + p1[2]) * 0.5f + 1.5f};
                                out.eye_origin = eye;
                                out.eye_end = {eye.x + std::cos(rad) * 34.0f,
                                               eye.y + std::sin(rad) * 34.0f, eye.z - 2.0f};
                                out.has_eye = true;
                            } else if ((group == 2 || group == 3) && !out.has_chest_capsule) {
                                out.chest_capsule = {p0, p1, r};
                                out.has_chest_capsule = true;
                            }
                        }
                    }
                }

                if (any_projected && max_x > min_x + 8 && max_y > min_y + 16) {
                    out.bounding_box = {min_x - 2, min_y - 2, (max_x - min_x) + 4,
                                        (max_y - min_y) + 4};
                }
            }
        }
    }

    out.feet_origin = {0.0f, 0.0f, 1.5f};
    out.ready = true;
    if (log_this)
        preview_diag_log("step=20_render_done");
    return out;
}

} // namespace skeet::ui
