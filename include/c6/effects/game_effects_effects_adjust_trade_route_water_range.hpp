#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteWaterRange
namespace GameEffects::Effects {
class AdjustTradeRouteWaterRange : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2432ab0
    virtual ~AdjustTradeRouteWaterRange();  // virtual slot 0
    // XP2 declaration 0x24adf80
    AdjustTradeRouteWaterRange();
    // XP2 declaration 0x23549a0
    static const char * GetTypeName();
    // XP2 declaration 0x23549b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23549c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2354a40
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2354a60
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x2354a70
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
