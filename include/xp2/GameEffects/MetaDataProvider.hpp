#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class MetaDataProvider {
public:
    // XP2 declaration 0x232eac0
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, GameCore::FixedPoint & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, GameCore::FixedPoint & value);
    // XP2 declaration 0x232eb10
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, std::__1::string & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, xp2::Type<"std::__1::string"> & value);
    // XP2 declaration 0x232eb60
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    // XP2 declaration 0x232ebd0
    // DWARF: bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::__1::string & value);
    bool GetValue(GameEffects::ModifierReference & modifier, const xp2::Type<"std::__1::string"> & fieldName, const GameEffects::ModifierObjectReference & subject, xp2::Type<"std::__1::string"> & value);
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x0
};

} // namespace xp2::GameEffects
