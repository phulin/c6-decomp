#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>

namespace GameCore::GameCulture::Reflection {

class CivicNode1 {
public:
    // Linux XP2 RVA 0x2746870
    ~CivicNode1() = default;
    // XP2 declaration 0x2746910
    bool operator==(const GameCore::GameCulture::Reflection::CivicNode1 & rhs) const;
    // Linux XP2 RVA 0x2746a00
    CivicNode1() = default;
    // Linux XP2 RVA 0x2746ca0
    CivicNode1(const GameCore::GameCulture::Reflection::CivicNode1 &) = default;
    // Linux XP2 RVA 0x2746f20
    CivicNode1(GameCore::GameCulture::Reflection::CivicNode1 &&) noexcept = default;
    // Linux XP2 RVA 0x2746fe0
    GameCore::GameCulture::Reflection::CivicNode1 & operator=(GameCore::GameCulture::Reflection::CivicNode1 &&) noexcept = default;
    // Linux XP2 RVA 0x2747060
    GameCore::GameCulture::Reflection::CivicNode1 & operator=(const GameCore::GameCulture::Reflection::CivicNode1 &) = default;

    GameCore::CivicTypes m_eType;  // 0x0
    GameCore::FixedPoint m_xCost;  // 0x4
    eastl::vector<GameCore::CivicTypes> m_vPrereqs{};  // 0x8
};

// XP2 DWARF size is 0x28 (32-byte native eastl::vector vs 24-byte host EASTL 3.27.01).
static_assert(sizeof(CivicNode1) == 0x8 + sizeof(eastl::vector<GameCore::CivicTypes>));

} // namespace GameCore::GameCulture::Reflection
