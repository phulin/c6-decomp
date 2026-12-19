#pragma once

#include "XP2/Types.hpp"

namespace GameCore::DiplomaticRelations::Reflection {

class Constants1 {
public:
    // Linux XP2 RVA 0x2747650
    ~Constants1() = default;
    // Linux XP2 RVA 0x2747680
    Constants1() = default;
    // Linux XP2 RVA 0x2747940
    Constants1(const GameCore::DiplomaticRelations::Reflection::Constants1 &) = default;
    // Linux XP2 RVA 0x2747bd0
    Constants1(GameCore::DiplomaticRelations::Reflection::Constants1 &&) noexcept = default;
    // Linux XP2 RVA 0x2747ca0
    GameCore::DiplomaticRelations::Reflection::Constants1 & operator=(GameCore::DiplomaticRelations::Reflection::Constants1 &&) noexcept = default;
    // Linux XP2 RVA 0x2747d20
    GameCore::DiplomaticRelations::Reflection::Constants1 & operator=(const GameCore::DiplomaticRelations::Reflection::Constants1 &) = default;

    GameCore::AllianceTypes m_eAlliance;  // 0x0
    int m_iLevel;  // 0x4
    String::Basic m_sAllEffectsText{};  // 0x8
    String::Basic m_sSingleEffectsText{};  // 0x10
};

static_assert(sizeof(Constants1) == 0x18);

} // namespace GameCore::DiplomaticRelations::Reflection
