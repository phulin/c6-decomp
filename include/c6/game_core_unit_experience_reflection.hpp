#pragma once

#if 0 // XP2 scaffold
// GameCore::UnitExperience::Reflection::Variants1
namespace GameCore::UnitExperience::Reflection {
struct Variants1 {
public:
    // XP2 declaration 0x27f4680
    ~Variants1();
    // XP2 declaration 0x28016a0
    GameCore::UnitExperience::Reflection::Variants1 & operator=(const GameCore::UnitExperience::Reflection::Variants1 &);
    // XP2 declaration 0x28016d0
    Variants1();
    int m_iExperience;  // offset 0x0
    int m_iExperienceForNextLevel;  // offset 0x4
    int m_iLevel;  // offset 0x8
    GameCore::UnitExperience::Reflection::NameString m_sVeteranName;  // offset 0x10
    // No separate body
    bool operator==(const GameCore::UnitExperience::Reflection::Variants1 &) const;
};
}
#endif // XP2 scaffold
