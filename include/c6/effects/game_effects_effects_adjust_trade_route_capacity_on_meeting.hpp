#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting
namespace GameEffects::Effects {
class AdjustTradeRouteCapacityOnMeeting : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2432a90
    virtual ~AdjustTradeRouteCapacityOnMeeting();  // virtual slot 0
    // XP2 declaration 0x24ada20
    AdjustTradeRouteCapacityOnMeeting();
    // XP2 declaration 0x23548b0
    static const char * GetTypeName();
    // XP2 declaration 0x23548c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23548d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2354950
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2354970
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x2354990
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    int m_Amount;  // offset 0x8
};
}
#endif // XP2 scaffold
