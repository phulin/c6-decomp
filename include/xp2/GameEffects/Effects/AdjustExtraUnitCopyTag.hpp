#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustExtraUnitCopyTag : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x234bb20
    static const char * GetTypeName();
    // XP2 declaration 0x234bb30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234bf40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x234bf50
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x234bf60
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2431bb0
    // XP2 declaration 0x2431bd0
    virtual ~AdjustExtraUnitCopyTag();
    // XP2 declaration 0x2488a10
    AdjustExtraUnitCopyTag();
private:
    xp2::Type<"std::__1::string"> m_Tag;  // 0x8
    int m_Amount;  // 0x20
};

} // namespace xp2::GameEffects::Effects
