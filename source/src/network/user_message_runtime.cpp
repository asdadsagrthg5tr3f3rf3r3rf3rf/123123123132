#include "skeet/network/user_message_runtime.hpp"
#include "skeet/client/runtime_storage.hpp"
#include "skeet/esp/user_message_handlers.hpp"
#include "skeet/rage/feedback_owner.hpp"
#include "skeet/script/say_text_message.hpp"
#include "skeet/engine/interface_call.hpp"
#include "skeet/engine/decoded_offset.hpp"
#include "skeet/misc/config.hpp"
#include "skeet/misc/logs.hpp"
#include <cstring>
#include <stdexcept>

namespace skeet::network {
namespace {
UserMessageRuntime* active = nullptr;
}
struct UserMessageRuntime::Data {
    client::ClientRuntimeStorage& storage;
    esp::UserMessageHandlers esp;
    rage::FeedbackPositionRuntime feedback;
    script::SayTextMessageRuntime chat;
    engine::DecodedOffset team;
    const BooleanConfig* reveals = nullptr;
    const IntegerConfig* reveal_options = nullptr;
    misc::NormalLog log;
    bool bound = false;

    static void enemy_chat(void* context, std::int32_t index, const char* name, const char* text) {
        auto& self = *static_cast<Data*>(context);
        if (!self.reveals || !self.reveal_options || !self.reveals->value ||
            !(self.reveal_options->value & misc::reveal_enemy_chat) || index < 1 || index > 64 ||
            !name || !text || !self.log.cvar)
            return;
        auto& image = self.storage.data();
        auto* engine_client = image.native_cell<void*>(0x4346A514u);
        auto* entities = image.native_cell<void*>(0x4346A890u);
        auto* local =
            engine::invoke<void*>(entities, 3, engine::invoke<std::int32_t>(engine_client, 12));
        auto* player = engine::invoke<void*>(entities, 3, index);
        if (!local || !player || local == player)
            return;
        const auto read_team = [&](const void* entity) {
            std::int32_t result;
            std::memcpy(&result, static_cast<const std::byte*>(entity) + std::ptrdiff_t(self.team),
                        sizeof result);
            return result;
        };
        const auto from = read_team(player), own = read_team(local);
        if ((from != 2 && from != 3) || (own != 2 && own != 3) || from == own)
            return;
        const auto sanitize = [](const char* value, std::size_t limit) {
            std::string result;
            for (std::size_t i = 0; i < limit && value[i]; ++i) {
                const auto c = static_cast<unsigned char>(value[i]);
                result += c >= 32 && c != 127 ? value[i] : ' ';
            }
            return result;
        };
        const auto sender = sanitize(name, 96), line = sanitize(text, 384);
        self.log.format("[Enemy Chat] %s: %s", sender.c_str(), line.c_str());
    }
    Data(client::ClientRuntimeStorage& s, const players::State& players, script::Bridge& bridge)
        : storage(s),
          esp(s.data_owner(), {s.data().native_cell<esp::EspOwnerRuntime*>(0x434758DCu),
                               s.data().native_cell<std::uint8_t>(0x4346754Cu), players}),
          feedback{s.owner_registries().at(0x43475930u)},
          chat{bridge, script::SayTextMessageNames(s.event_names()), this, enemy_chat},
          team{s.offsets().globals, 0x434688B0u, 0x4346A518u, 0x8B5586F6u, 0} {}
};
UserMessageRuntime::UserMessageRuntime(client::ClientRuntimeStorage& storage,
                                       const players::State& players, script::Bridge& bridge)
    : data_(std::make_unique<Data>(storage, players, bridge)) {}
UserMessageRuntime::~UserMessageRuntime() {
    if (!data_->bound)
        return;
    esp::unbind_user_message_handlers(data_->esp);
    rage::unbind_feedback_position_runtime(data_->feedback);
    script::unbind_say_text_message_runtime(data_->chat);
    if (active == this)
        active = nullptr;
}
void UserMessageRuntime::bind() {
    if (active || data_->bound)
        throw std::logic_error("SDK user-message contexts are already bound");
    esp::bind_user_message_handlers(data_->esp);
    rage::bind_feedback_position_runtime(data_->feedback);
    auto& image = data_->storage.data();
    auto& descriptors = data_->storage.configuration().descriptors;
    data_->reveals =
        static_cast<const BooleanConfig*>(find_config(descriptors, misc::reveals_hash));
    data_->reveal_options =
        static_cast<const IntegerConfig*>(find_config(descriptors, misc::reveals_options_hash));
    data_->log.disabled = &image.native_cell<std::uint8_t>(0x43468E58u);
    data_->log.cvar = image.native_cell<void*>(0x4346A87Cu);
    data_->log.hud_slot = &image.native_cell<misc::ColoredLogRing*>(0x434758CCu);
    script::bind_say_text_message_runtime(data_->chat);
    data_->bound = true;
    active = this;
}
bool UserMessageRuntime::bound_to(const engine::NativeDataImage& image) const noexcept {
    return data_->bound && &data_->storage.data() == &image;
}
bool user_message_contexts_ready(const engine::NativeDataImage& image) noexcept {
    return active && active->bound_to(image);
}
}
