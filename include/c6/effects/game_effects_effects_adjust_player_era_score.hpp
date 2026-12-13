#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerEraScore
namespace GameEffects::Effects {
class AdjustPlayerEraScore : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2435fd0
    virtual ~AdjustPlayerEraScore();  // virtual slot 0
    // XP2 declaration 0x2586ad0
    AdjustPlayerEraScore();
    // XP2 declaration 0x23a5c80
    static const char * GetTypeName();
    // XP2 declaration 0x23a5c90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23a5ca0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23a5d70
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x23a5dc0
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
private:
    int m_iAmount;  // offset 0x8
    int m_iMinScore;  // offset 0xc
};
}
#endif // XP2 scaffold
