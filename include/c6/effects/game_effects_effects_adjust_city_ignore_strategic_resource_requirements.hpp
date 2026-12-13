#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements
namespace GameEffects::Effects {
class AdjustCityIgnoreStrategicResourceRequirements : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2435b70
    virtual ~AdjustCityIgnoreStrategicResourceRequirements();  // virtual slot 0
    // XP2 declaration 0x257bd70
    AdjustCityIgnoreStrategicResourceRequirements();
    // XP2 declaration 0x23a3490
    static const char * GetTypeName();
    // XP2 declaration 0x23a34a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a34b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a3510
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x23a3530
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    bool m_Ignore;  // offset 0x8
};
}
#endif // XP2 scaffold
