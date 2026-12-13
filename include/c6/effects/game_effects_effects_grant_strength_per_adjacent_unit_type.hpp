#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantStrengthPerAdjacentUnitType
namespace GameEffects::Effects {
class GrantStrengthPerAdjacentUnitType : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x24ef4c0
    GrantStrengthPerAdjacentUnitType();
    // No separate body
    GrantStrengthPerAdjacentUnitType(const GameEffects::Effects::GrantStrengthPerAdjacentUnitType &);
    // No separate body
    GrantStrengthPerAdjacentUnitType(GameEffects::Effects::GrantStrengthPerAdjacentUnitType &&);
    // No separate body
    GameEffects::Effects::GrantStrengthPerAdjacentUnitType & operator=(const GameEffects::Effects::GrantStrengthPerAdjacentUnitType &);
    // No separate body
    GameEffects::Effects::GrantStrengthPerAdjacentUnitType & operator=(GameEffects::Effects::GrantStrengthPerAdjacentUnitType &&);
    // XP2 declaration 0x24348b0
    // XP2 declaration 0x24348e0
    virtual ~GrantStrengthPerAdjacentUnitType();  // virtual slot 0
    // XP2 declaration 0x236d290
    static const char * GetTypeName();
    // XP2 declaration 0x236d2a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d2b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x236d3e0
    virtual void AttachModifier(int modifierId);  // virtual slot 1
    // XP2 declaration 0x236d3f0
    virtual void DetachModifier(int modifierId);  // virtual slot 2
    // XP2 declaration 0x236d400
    virtual void BeforeUpdate(int modifierId);  // virtual slot 3
    // XP2 declaration 0x236d410
    virtual void AfterUpdate(int modifierId);  // virtual slot 4
    // XP2 declaration 0x236d420
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 5
    // XP2 declaration 0x236d6a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);  // virtual slot 6
    // XP2 declaration 0x24348a0
    virtual bool SupportsRemove() const;  // virtual slot 7
    // XP2 declaration 0x236d6b0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x236d6e0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x236d6f0
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
private:
    GameEffects::Instance * m_pGameEffects;  // offset 0x8
    GameEffects::ModifierId m_ModifierId;  // offset 0x10
    GameEffects::ModifierObjectReference m_Owner;  // offset 0x28
    int m_iAmountPerType;  // offset 0x38
    int m_iCalculatedAmount;  // offset 0x3c
    GameCore::UnitTypes m_eUnitType;  // offset 0x40
};
}
#endif // XP2 scaffold
