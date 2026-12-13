#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerImprovedRouteLevel
namespace GameEffects::Effects {
class AdjustPlayerImprovedRouteLevel : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2432100
    virtual ~AdjustPlayerImprovedRouteLevel();  // virtual slot 0
    // XP2 declaration 0x2496760
    AdjustPlayerImprovedRouteLevel();
    // XP2 declaration 0x234ebd0
    static const char * GetTypeName();
    // XP2 declaration 0x234ebe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234ebf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234ec70
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234ec90
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iImprovedRouteLevel;  // offset 0x8
};
}
#endif // XP2 scaffold
