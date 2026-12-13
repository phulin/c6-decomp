#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerProperty
namespace GameEffects::Effects {
class AdjustPlayerProperty : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24322d0
    virtual ~AdjustPlayerProperty();  // virtual slot 0
    // XP2 declaration 0x249ade0
    AdjustPlayerProperty();
    // XP2 declaration 0x234fa80
    static const char * GetTypeName();
    // XP2 declaration 0x234fa90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234faa0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234fb90
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x234fc00
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    int32_t m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
