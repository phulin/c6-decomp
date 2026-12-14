#pragma once

#include <cstdint>

namespace GameCore {
struct HashID {
    std::uint32_t ID = UINT32_MAX;
    HashID() = default;
    // Linux XP2 RVA 0x264cca0
    HashID(std::uint32_t id) : ID(id) {}
    // Linux XP2 RVA 0x27807f0
    HashID(std::int32_t id) : ID(static_cast<std::uint32_t>(id)) {}
    // Linux XP2 RVA 0x2d98960
    [[nodiscard]] bool IsValid() const { return ID != UINT32_MAX; }
    // Linux XP2 RVA 0x2817890
    void SetInvalid() { ID = UINT32_MAX; }
    // Linux XP2 RVA 0x270bba0
    operator std::uint32_t() const { return ID; }
};
}
