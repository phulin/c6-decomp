#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustGameProperty
namespace GameEffects::Effects {
class AdjustGameProperty : public GameEffects::Effects::GameEffect {
public:
    // XP2 declaration 0x2431d80
    virtual ~AdjustGameProperty();  // virtual slot 0
    // XP2 declaration 0x248d000
    AdjustGameProperty();
    // XP2 declaration 0x234cb70
    static const char * GetTypeName();
    // XP2 declaration 0x234cb80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234cb90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x234cc80
    virtual bool Apply(GameEffects::GameReference object);  // virtual slot 13
    // XP2 declaration 0x234ccd0
    virtual bool Remove(GameEffects::GameReference object);  // virtual slot 14
private:
    uint32_t m_Key;  // offset 0x8
    int32_t m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
