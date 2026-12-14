#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustExtraUnitCopy : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x234b890
    static const char * GetTypeName();
    // XP2 declaration 0x234b8a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x234baf0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x234bb00
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x234bb10
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2431b50
    // XP2 declaration 0x2431b60
    virtual ~AdjustExtraUnitCopy();
    // XP2 declaration 0x2488490
    AdjustExtraUnitCopy();
private:
    GameCore::UnitTypes m_Unit;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace xp2::GameEffects::Effects
