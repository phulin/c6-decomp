#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerImmediateTradingPost
namespace GameEffects::Effects {
class AdjustPlayerImmediateTradingPost : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24362d0
    virtual ~AdjustPlayerImmediateTradingPost();  // virtual slot 0
    // XP2 declaration 0x258ec10
    AdjustPlayerImmediateTradingPost();
    // XP2 declaration 0x23a78d0
    static const char * GetTypeName();
    // XP2 declaration 0x23a78e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a78f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a7970
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a7990
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iImmediateTradingPost;  // offset 0x8
};
}
#endif // XP2 scaffold
