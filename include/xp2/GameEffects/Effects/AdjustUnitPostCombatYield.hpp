#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitPostCombatYield : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x23d83f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8630
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23d8640
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23d8650
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2438660
    // XP2 declaration 0x2438680
    virtual ~AdjustUnitPostCombatYield();
    // XP2 declaration 0x2614e40
    AdjustUnitPostCombatYield();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    GameCore::YieldTypes m_eYield;  // 0x18
    int m_iPercentDefeatedStrength;  // 0x1c
    bool m_bOnlyWhenDefeatedEarlierEraUnit;  // 0x20
    bool m_bReligiousCombat;  // 0x21
};

} // namespace xp2::GameEffects::Effects
