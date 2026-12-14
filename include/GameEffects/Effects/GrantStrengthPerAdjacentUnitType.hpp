#pragma once

#include "xp2/types.hpp"
#include "GameEffects/IModifierEffect.hpp"

#include <string>

namespace GameEffects::Effects {

class GrantStrengthPerAdjacentUnitType : public GameEffects::IModifierEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d2b0
    bool Initialize(const GameEffects::EffectParameters & parameters) override;
    void AttachModifier(int modifierId) override;
    void DetachModifier(int modifierId) override;
    void BeforeUpdate(int modifierId) override;
    void AfterUpdate(int modifierId) override;
    // XP2 declaration 0x236d420
    bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId) override;
    bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId) override;
    // XP2 declaration 0x236d6b0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const override;
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const override;
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x24348b0
    // XP2 declaration 0x24348e0
    virtual ~GrantStrengthPerAdjacentUnitType();
    // XP2 declaration 0x24ef4c0
    GrantStrengthPerAdjacentUnitType();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ModifierObjectReference m_Owner;  // 0x28
    int m_iAmountPerType;  // 0x38
    int m_iCalculatedAmount;  // 0x3c
    GameCore::UnitTypes m_eUnitType;  // 0x40
};

} // namespace GameEffects::Effects
