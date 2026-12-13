#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustForbidLandRoute
namespace GameEffects::Effects {
class AdjustForbidLandRoute : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2431ca0
    virtual ~AdjustForbidLandRoute();  // virtual slot 0
    // XP2 declaration 0x248aa60
    AdjustForbidLandRoute();
    // XP2 declaration 0x234c500
    static const char * GetTypeName();
    // XP2 declaration 0x234c510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234c520
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234c580
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234c5b0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x234c5e0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    bool m_Domestic;  // offset 0x8
};
}
#endif // XP2 scaffold
