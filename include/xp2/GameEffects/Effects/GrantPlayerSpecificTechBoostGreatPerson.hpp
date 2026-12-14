#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class GrantPlayerSpecificTechBoostGreatPerson : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x236bf90
    static const char * GetTypeName();
    // XP2 declaration 0x236bfa0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c1c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x236c1d0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x236c1e0
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x24eb1f0
    GrantPlayerSpecificTechBoostGreatPerson();
    // XP2 declaration 0x24eb240
    ~GrantPlayerSpecificTechBoostGreatPerson();
private:
    GameEffects::ModifierObjectReference m_Owner;  // 0x8
    GameCore::TechTypes m_TechType;  // 0x18
    bool m_bGrantTechIfBoosted;  // 0x1c
};

} // namespace xp2::GameEffects::Effects
