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
    // XP2 declaration 0x236e060
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236e130
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x236e370
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
    // XP2 declaration 0x236e380
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::UnitTypes m_UnitType;  // offset 0x8
    bool m_UniqueOverride;  // offset 0xc
    bool m_bIgnoreCenter;  // offset 0xd
};
}
#endif // XP2 scaffold
