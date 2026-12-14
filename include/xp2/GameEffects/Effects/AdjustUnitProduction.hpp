#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/IModifierEffect.hpp"

namespace xp2::GameEffects::Effects {

class AdjustUnitProduction : public GameEffects::IModifierEffect {
public:
    // XP2 declaration 0x235a210
    static const char * GetTypeName();
    // XP2 declaration 0x235a220
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a810
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x235a820
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x235a830
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    virtual bool GetMetaDataValue(const xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2433520
    // XP2 declaration 0x2433550
    virtual ~AdjustUnitProduction();
    // XP2 declaration 0x24c59c0
    AdjustUnitProduction();
private:
    xp2::Type<"Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1, 0> >"> m_Units;  // 0x8
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_ProductionModifiers;  // 0x20
};

} // namespace xp2::GameEffects::Effects
