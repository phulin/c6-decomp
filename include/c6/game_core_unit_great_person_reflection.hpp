#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitGreatPerson::Reflection::Variants1
namespace GameCore::UnitGreatPerson::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27f4640
    ~Variants1();
    // XP2 declaration 0x28034b0
    Variants1();
    // XP2 declaration 0x28034f0
    GameCore::UnitGreatPerson::Reflection::Variants1 & operator=(const GameCore::UnitGreatPerson::Reflection::Variants1 &);
    GameCore::GreatPersonIndividualTypes m_eIndividual;  // offset 0x0
    GameCore::GreatPersonClassTypes m_eClass;  // offset 0x4
    int m_iActionCharges;  // offset 0x8
    bool m_bHasPassiveEffect;  // offset 0xc
    String::Basic m_sPassiveNameText;  // offset 0x10
    String::Basic m_sPassiveEffectText;  // offset 0x18
    // No separate body
    bool operator==(const GameCore::UnitGreatPerson::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
