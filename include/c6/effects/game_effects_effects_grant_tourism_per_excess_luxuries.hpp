#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantTourismPerExcessLuxuries
namespace GameEffects::Effects {
class GrantTourismPerExcessLuxuries : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2434900
    virtual ~GrantTourismPerExcessLuxuries();  // virtual slot 0
    // XP2 declaration 0x24efa30
    GrantTourismPerExcessLuxuries();
    // XP2 declaration 0x236d700
    static const char * GetTypeName();
    // XP2 declaration 0x236d710
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d720
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236d7a0
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x236d8c0
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
    // XP2 declaration 0x236d8d0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
