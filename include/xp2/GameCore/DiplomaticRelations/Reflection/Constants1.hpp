#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::DiplomaticRelations::Reflection {

class Constants1 {
public:
    // XP2 declaration 0x2747650
    ~Constants1();
    // XP2 declaration 0x2747680
    Constants1();
    // XP2 declaration 0x2747940
    Constants1(const GameCore::DiplomaticRelations::Reflection::Constants1 &);
    // XP2 declaration 0x2747bd0
    Constants1(GameCore::DiplomaticRelations::Reflection::Constants1 &&);
    // XP2 declaration 0x2747ca0
    GameCore::DiplomaticRelations::Reflection::Constants1 & operator=(GameCore::DiplomaticRelations::Reflection::Constants1 &&);
    // XP2 declaration 0x2747d20
    GameCore::DiplomaticRelations::Reflection::Constants1 & operator=(const GameCore::DiplomaticRelations::Reflection::Constants1 &);
private:
    GameCore::AllianceTypes m_eAlliance;  // 0x0
    int m_iLevel;  // 0x4
    String::Basic m_sAllEffectsText;  // 0x8
    String::Basic m_sSingleEffectsText;  // 0x10
};

} // namespace xp2::GameCore::DiplomaticRelations::Reflection
