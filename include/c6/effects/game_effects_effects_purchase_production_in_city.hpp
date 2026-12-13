#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::PurchaseProductionInCity
namespace GameEffects::Effects {
class PurchaseProductionInCity : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2434d30
    virtual ~PurchaseProductionInCity();  // virtual slot 0
    // XP2 declaration 0x24f9c10
    PurchaseProductionInCity();
    // XP2 declaration 0x2370f10
    static const char * GetTypeName();
    // XP2 declaration 0x2370f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2370f30
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2370f50
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x2371070
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
    // XP2 declaration 0x2371080
    virtual bool SupportsRemove() const;  // virtual slot 7
};
}
#endif // XP2 scaffold
