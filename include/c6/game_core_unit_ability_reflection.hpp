#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitAbility::Reflection::Variants1
namespace GameCore::UnitAbility::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27f4630
    ~Variants1();
    // XP2 declaration 0x27fb120
    Variants1();
    // XP2 declaration 0x27fb130
    GameCore::UnitAbility::Reflection::Variants1 & operator=(const GameCore::UnitAbility::Reflection::Variants1 &);
    Types::Vector<GameCore::UnitAbilityTypes, Types::LinearAlloc::Default<1, 0> > m_aAbilities;  // offset 0x0
    // No separate body
    bool operator==(const GameCore::UnitAbility::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
