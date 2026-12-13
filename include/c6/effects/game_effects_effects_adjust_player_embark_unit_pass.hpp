#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEmbarkUnitPass
namespace GameEffects::Effects {
class AdjustPlayerEmbarkUnitPass : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2432020
    virtual ~AdjustPlayerEmbarkUnitPass();  // virtual slot 0
    // XP2 declaration 0x2494180
    AdjustPlayerEmbarkUnitPass();
    // XP2 declaration 0x234e4e0
    static const char * GetTypeName();
    // XP2 declaration 0x234e4f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234e500
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234e570
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234e590
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::UnitTypes m_Unit;  // offset 0x8
};
}
#endif // XP2 scaffold
