#pragma once
#include "skeet/menu/preview_animation.hpp"
#include "skeet/core.hpp"
#include "skeet/esp/config.hpp"
#include "skeet/esp/model_color_config.hpp"
#include "skeet/esp/projection.hpp"
#include "skeet/esp/skeleton.hpp"
#include "skeet/rage_geometry.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <string>

namespace skeet::effects {
class ModelRenderRuntime;
}
namespace skeet::ui {
class RendererContainer;

struct EnemyEspPreviewEngine {
    void* client_module = nullptr;
    void* material_system = nullptr;
    void* studio_renderer = nullptr;
    void* model_cache = nullptr;
    effects::ModelRenderRuntime* model_render = nullptr;
    void* const* local_player = nullptr;
    void* model_info = nullptr;
};

struct EnemyEspPreviewFrame {
    bool ready = false;
    std::uint32_t texture_index = UINT32_MAX;
    std::int32_t texture_width = 0;
    std::int32_t texture_height = 0;
    Rectangle viewport{};
    Rectangle bounding_box{};
    esp::Projection projection{};
    RageVector camera_origin{};
    float animation_time = 0.0f;
    float facing_yaw = 0.0f;
    std::vector<esp::SkeletonBone> skeleton_bones;
    std::vector<Matrix3x4> bone_transforms;
    bool has_head_capsule = false;
    RageCapsule head_capsule{};
    bool has_chest_capsule = false;
    RageCapsule chest_capsule{};
    bool has_eye = false;
    esp::Vector3 eye_origin{};
    esp::Vector3 eye_end{};
    esp::Vector3 feet_origin{};
};

class EnemyEspPreview3D {
public:
    EnemyEspPreview3D() noexcept = default;
    ~EnemyEspPreview3D();
    EnemyEspPreview3D(const EnemyEspPreview3D&) = delete;
    EnemyEspPreview3D& operator=(const EnemyEspPreview3D&) = delete;

    void warm_up(const EnemyEspPreviewEngine& engine);
    void shutdown(RendererContainer* renderer = nullptr) noexcept;
    EnemyEspPreviewFrame render(const EnemyEspPreviewEngine& engine, RendererContainer& renderer,
                                Rectangle viewport, Point screen, bool visible_tab,
                                float user_yaw_offset, const esp::PlayerEspConfig& esp_config,
                                const esp::OccludedModelColorGroup& model_config);

private:
    bool ensure_initialized(const EnemyEspPreviewEngine& engine);
    bool ensure_render_target(void* material_system);
    bool resolve_client_functions(void* client_module) noexcept;
    bool select_idle_sequence(void* model_cache, bool lobby) noexcept;
    void* current_d3d_texture() const noexcept;

    struct ClientFunctions {
        void* ctor = nullptr;
        void* dtor = nullptr;
        void* set_mdl_name = nullptr;
        void* set_merged_mdl = nullptr;
        void* setup_bones = nullptr;
    };

    ClientFunctions functions_{};
    void* render_target_ = nullptr;
    std::uint32_t texture_slot_ = UINT32_MAX;
    std::int32_t rt_width_ = 256;
    std::int32_t rt_height_ = 352;
    alignas(16) std::array<std::byte, 0x75C> merged_mdl_{};
    PreviewAnimation animation_{};
    bool mdl_constructed_ = false;
    bool mdl_loaded_ = false;
    bool weapon_loaded_ = false;
    std::string agent_;
    double next_agent_check_ = 0;
    unsigned warmup_frames_ = 0;
    bool init_failed_ = false;
    double start_time_seconds_ = 0.0;
    bool has_start_time_ = false;
};

} // namespace skeet::ui
