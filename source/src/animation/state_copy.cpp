#include "skeet/animation/state_copy.hpp"
#include "skeet/engine/interface_call.hpp"
#include <cstdint>
#include <cstring>

namespace skeet::animation {
namespace {
template <class T> T read(const void* object, std::size_t offset) noexcept {
    T value;
    std::memcpy(&value, static_cast<const std::byte*>(object) + offset, sizeof value);
    return value;
}
template <class T> void write(void* object, std::size_t offset, const T& value) noexcept {
    std::memcpy(static_cast<std::byte*>(object) + offset, &value, sizeof value);
}
void purge(void* vector, void* allocator) {
    if (read<std::int32_t>(vector, 8) < 0)
        return;
    const auto address = read<std::uint32_t>(vector, 0);
    if (address) {
        engine::invoke<void>(allocator, 5, reinterpret_cast<void*>(std::uintptr_t(address)));
        write(vector, 0, std::uint32_t(0));
    }
    write(vector, 4, std::uint32_t(0));
}
}
void copy_animation_state_for_prediction(void* scratch, const void* live) noexcept {
    std::memcpy(scratch, live, copied_animation_state_size);
    initialize_animation_state_vector(scratch);
}
void restore_animation_state_from_backup(void* live, const void* backup) noexcept {
    // The entity pointers and vector header still belong to the live state.
    auto* target = static_cast<std::byte*>(live);
    const auto* source = static_cast<const std::byte*>(backup);
    std::memcpy(target, source, 0x5C);
    std::memcpy(target + 0x6C, source + 0x6C, 0x13C - 0x6C);
    std::memcpy(target + 0x150, source + 0x150, copied_animation_state_size - 0x150);
}
void initialize_animation_state_vector(void* state) noexcept {
    for (std::size_t offset = 0x13c; offset <= 0x14c; offset += 4)
        write(state, offset, std::uint32_t(0));
}
void release_animation_state_vector(void* state, void* allocator) {
    auto* vector = static_cast<std::byte*>(state) + 0x13c;
    write(vector, 0xc, std::uint32_t(0));
    purge(vector, allocator);
    write(vector, 0x10, read<std::uint32_t>(vector, 0));
    purge(vector, allocator);
}
} // namespace skeet::animation
