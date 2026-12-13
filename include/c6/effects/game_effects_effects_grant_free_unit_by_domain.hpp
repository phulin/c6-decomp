#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitByDomain
namespace GameEffects::Effects {
class GrantFreeUnitByDomain : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2434570
    // XP2 declaration 0x24345a0
    virtual ~GrantFreeUnitByDomain();  // virtual slot 0
    // XP2 declaration 0x24e7b10
    GrantFreeUnitByDomain();
    // XP2 declaration 0x236b100
    static const char * GetTypeName();
    // XP2 declaration 0x236b110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b120
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236b210
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x236b360
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
    // XP2 declaration 0x236b370
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    std::__1::string m_Domain;  // offset 0x8
};
}
#endif // XP2 scaffold
