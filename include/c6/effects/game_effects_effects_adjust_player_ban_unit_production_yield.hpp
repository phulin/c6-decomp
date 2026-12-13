#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanUnitProductionYield
namespace GameEffects::Effects {
class AdjustPlayerBanUnitProductionYield : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2437ce0
    virtual ~AdjustPlayerBanUnitProductionYield();  // virtual slot 0
    // XP2 declaration 0x25fc450
    AdjustPlayerBanUnitProductionYield();
    // XP2 declaration 0x23d2bd0
    static const char * GetTypeName();
    // XP2 declaration 0x23d2be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d2c40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23d2cb0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23d2cd0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x23d2cf0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::YieldTypes m_eProductionYield;  // offset 0x8
};
}
#endif // XP2 scaffold
