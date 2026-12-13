#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier
namespace GameEffects::Effects {
class UnitTransferCityAsGiftAndApplyModifier : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2434e60
    // XP2 declaration 0x2434e90
    virtual ~UnitTransferCityAsGiftAndApplyModifier();  // virtual slot 0
    // XP2 declaration 0x24fbfd0
    UnitTransferCityAsGiftAndApplyModifier();
    // XP2 declaration 0x2372120
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x2372100
    static const char * GetTypeName();
    // XP2 declaration 0x2372110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2372220
    virtual bool Apply(GameEffects::UnitReference object);  // virtual slot 13
    // XP2 declaration 0x23723b0
    virtual bool Remove(GameEffects::UnitReference object);  // virtual slot 14
    // XP2 declaration 0x23723c0
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameEffects::Instance * m_pGameEffects;  // offset 0x8
    GameEffects::ModifierId m_ModifierId;  // offset 0x10
};
}
#endif // XP2 scaffold
