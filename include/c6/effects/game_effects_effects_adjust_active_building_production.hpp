#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustActiveBuildingProduction
namespace GameEffects::Effects {
class AdjustActiveBuildingProduction : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2430f70
    virtual ~AdjustActiveBuildingProduction();  // virtual slot 0
    // XP2 declaration 0x246c050
    AdjustActiveBuildingProduction();
    // XP2 declaration 0x23446f0
    static const char * GetTypeName();
    // XP2 declaration 0x2344700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2344710
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23447d0
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x2344810
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    GameCore::BuildingTypes m_Building;  // offset 0x8
    int m_ProductionModifier;  // offset 0xc
};
}
#endif // XP2 scaffold
