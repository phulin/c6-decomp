#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidUnitBuild
namespace GameEffects::Effects {
class AdjustPlayerValidUnitBuild : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2432680
    virtual ~AdjustPlayerValidUnitBuild();  // virtual slot 0
    // XP2 declaration 0x24a3f30
    AdjustPlayerValidUnitBuild();
    // XP2 declaration 0x2352300
    static const char * GetTypeName();
    // XP2 declaration 0x2352310
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2352320
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2352390
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23523b0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    GameCore::UnitTypes m_Unit;  // offset 0x8
};
}
#endif // XP2 scaffold
