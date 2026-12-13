#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerNoOccupationPenalties
namespace GameEffects::Effects {
class AdjustPlayerNoOccupationPenalties : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2432210
    virtual ~AdjustPlayerNoOccupationPenalties();  // virtual slot 0
    // XP2 declaration 0x2498da0
    AdjustPlayerNoOccupationPenalties();
    // XP2 declaration 0x234f500
    static const char * GetTypeName();
    // XP2 declaration 0x234f510
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234f520
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234f590
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234f5b0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    bool m_bNoPenalties;  // offset 0x8
};
}
#endif // XP2 scaffold
