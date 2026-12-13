#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AssignDistrictProperty
namespace GameEffects::Effects {
class AssignDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x24339b0
    // XP2 declaration 0x24339e0
    virtual ~AssignDistrictProperty();  // virtual slot 0
    // XP2 declaration 0x24cf6d0
    AssignDistrictProperty();
    // XP2 declaration 0x235d390
    static const char * GetTypeName();
    // XP2 declaration 0x235d3a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235d3b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235d5c0
    virtual bool Apply(GameEffects::DistrictReference object);  // virtual slot 13
    // XP2 declaration 0x235d690
    virtual bool Remove(GameEffects::DistrictReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    std::__1::string m_Value;  // offset 0x10
    std::__1::string m_RemoveValue;  // offset 0x28
};
}
#endif // XP2 scaffold
