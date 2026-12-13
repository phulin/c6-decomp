#pragma once

#if 0 // XP2 scaffold
// GameCore::GameTechs::Reflection::TechNode1
namespace GameCore::GameTechs::Reflection {
struct TechNode1 {
public:
    // XP2 declaration 0x276a3a0
    ~TechNode1();
    // XP2 declaration 0x276a510
    TechNode1();
    // XP2 declaration 0x276a7b0
    TechNode1(const GameCore::GameTechs::Reflection::TechNode1 &);
    // XP2 declaration 0x276aa30
    TechNode1(GameCore::GameTechs::Reflection::TechNode1 &&);
    // XP2 declaration 0x276aaf0
    GameCore::GameTechs::Reflection::TechNode1 & operator=(GameCore::GameTechs::Reflection::TechNode1 &&);
    // XP2 declaration 0x276ab70
    GameCore::GameTechs::Reflection::TechNode1 & operator=(const GameCore::GameTechs::Reflection::TechNode1 &);
    GameCore::TechTypes m_eType;  // offset 0x0
    GameCore::FixedPoint m_xCost;  // offset 0x4
    eastl::vector<GameCore::TechTypes, eastl::allocator> m_vPrereqs;  // offset 0x8
    // XP2 declaration 0x276a420
    bool operator==(const GameCore::GameTechs::Reflection::TechNode1 & rhs) const;
    // No separate body
    bool operator!=(const GameCore::GameTechs::Reflection::TechNode1 &) const;
};
}
#endif // XP2 scaffold
