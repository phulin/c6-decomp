#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitInEachDistrict
namespace GameEffects::Effects {
class GrantUnitInEachDistrict : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2434990
    virtual ~GrantUnitInEachDistrict();  // virtual slot 0
    // XP2 declaration 0x24f0a70
    GrantUnitInEachDistrict();
    // XP2 declaration 0x236dfa0
    static const char * GetTypeName();
    // XP2 declaration 0x236dfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::UnitTypes m_UnitType;  // offset 0x8
    bool m_UniqueOverride;  // offset 0xc
    bool m_bIgnoreCenter;  // offset 0xd
};
}
#endif // XP2 scaffold
