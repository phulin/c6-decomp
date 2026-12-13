#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantCityOwnerInfluenceTokenWonder
namespace GameEffects::Effects {
class GrantCityOwnerInfluenceTokenWonder : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2434390
    virtual ~GrantCityOwnerInfluenceTokenWonder();  // virtual slot 0
    // XP2 declaration 0x24e29c0
    GrantCityOwnerInfluenceTokenWonder();
    // XP2 declaration 0x2369bd0
    static const char * GetTypeName();
    // XP2 declaration 0x2369be0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369bf0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2369c70
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x2369c90
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    GameCore::YieldTypes m_Yield;  // offset 0x8
    int m_Amount;  // offset 0xc
};
}
#endif // XP2 scaffold
