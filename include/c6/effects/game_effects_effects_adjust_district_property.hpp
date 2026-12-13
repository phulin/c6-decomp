#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictProperty
namespace GameEffects::Effects {
class AdjustDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x2431980
    virtual ~AdjustDistrictProperty();  // virtual slot 0
    // XP2 declaration 0x2483eb0
    AdjustDistrictProperty();
    // XP2 declaration 0x234aa20
    static const char * GetTypeName();
    // XP2 declaration 0x234aa30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234aa40
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234ab30
    virtual bool Apply(GameEffects::DistrictReference object);  // virtual slot 13
    // XP2 declaration 0x234ab80
    virtual bool Remove(GameEffects::DistrictReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    int32_t m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
