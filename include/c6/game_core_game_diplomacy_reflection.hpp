#pragma once

#if 0 // XP2 scaffold
// GameCore::DiplomaticRelations::Reflection::Constants1
namespace GameCore::DiplomaticRelations::Reflection {
struct Constants1 {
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
    GameCore::AllianceTypes m_eAlliance;  // offset 0x0
    int m_iLevel;  // offset 0x4
    String::Basic m_sAllEffectsText;  // offset 0x8
    String::Basic m_sSingleEffectsText;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::DiplomaticRelations::Reflection::GameSpeed_Constants1
namespace GameCore::DiplomaticRelations::Reflection {
struct GameSpeed_Constants1 {
public:
    int m_iMin_War_or_Peace;  // offset 0x0
    int m_iDenounce;  // offset 0x4
};
}
#endif // XP2 scaffold
