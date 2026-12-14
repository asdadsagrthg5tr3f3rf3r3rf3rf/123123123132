#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>

namespace skeet::ui {
// The legacy CMDL constructor initializes handle, RGBA, skin, body, sequence,
// LOD, playback rate and time in that order. Validate the whole group before
// using it. In particular a handle at +0x40 cannot imply a clock at +0x64.
struct PreviewAnimation {
    std::size_t handle = 0;
    constexpr std::size_t sequence() const {
        return handle + 0x10;
    }
    constexpr std::size_t time() const {
        return handle + 0x1c;
    }
    template <class T> static T read(std::span<const std::byte> bytes, std::size_t at) noexcept {
        T v{};
        std::memcpy(&v, bytes.data() + at, sizeof v);
        return v;
    }
    static PreviewAnimation from_constructor(std::span<const std::byte> bytes) noexcept {
        PreviewAnimation found;
        for (std::size_t off = 0x20; off <= 0x58 && off + 0x20 <= bytes.size(); off += 4) {
            if (read<std::uint16_t>(bytes, off) != 0xffffu ||
                read<std::uint32_t>(bytes, off + 4) != 0xffffffffu ||
                read<std::uint32_t>(bytes, off + 8) || read<std::uint32_t>(bytes, off + 12) ||
                read<std::uint32_t>(bytes, off + 16) || read<std::uint32_t>(bytes, off + 20) ||
                read<float>(bytes, off + 24) != 30.f || read<float>(bytes, off + 28) != 0.f)
                continue;
            if (found.handle)
                return {};
            found.handle = off;
        }
        return found;
    }
};
}
