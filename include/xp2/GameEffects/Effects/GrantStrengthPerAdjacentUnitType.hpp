#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantStrengthPerAdjacentUnitType : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x236d290
    static const char * GetTypeName();
    // XP2 declaration 0x236d2a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d2b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236d3e0
    virtual void AttachModifier(int modifierId);
    // XP2 declaration 0x236d3f0
    virtual void DetachModifier(int modifierId);
    // XP2 declaration 0x236d400
    virtual void BeforeUpdate(int modifierId);
    // XP2 declaration 0x236d410
    virtual void AfterUpdate(int modifierId);
    // XP2 declaration 0x236d420
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236d6a0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236d6b0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x236d6e0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x236d6f0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x24348a0
    virtual bool SupportsRemove() const;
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

} // namespace xp2::GameEffects::Effects
