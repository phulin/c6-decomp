#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustPlayerStrengthModifier : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x2350290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350940
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2350970
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2350980
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x24323a0
    // XP2 declaration 0x24323d0
    virtual ~AdjustPlayerStrengthModifier();
    // XP2 declaration 0x249cfe0
    AdjustPlayerStrengthModifier();
private:
    GameEffects::Instance * m_pGameEffects;  // 0x8
    GameEffects::ModifierId m_ModifierId;  // 0x10
    GameEffects::ModifierObjectReference m_Owner;  // 0x28
    int m_Amount;  // 0x38
    int m_StackPercent;  // 0x3c
    int m_Max;  // 0x40
    uint32_t m_Key;  // 0x44
    GameCore::FixedPoint m_Scalar;  // 0x48
    int m_AdvanceStartMultiplier;  // 0x4c
    bool m_bInversePlayerScaling;  // 0x50
    int m_AmountApplied;  // 0x54
};

} // namespace xp2::GameEffects::Effects
