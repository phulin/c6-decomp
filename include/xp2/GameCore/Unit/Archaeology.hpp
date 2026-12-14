#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class Archaeology {
public:
    // XP2 declaration 0x2c12520
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
private:
    xp2::Type<"GameCore::ParentPtr<GameCore::Unit::Instance>"> m_pUnit;  // 0x0
    xp2::Type<"GameCore::Unit::Archaeology::Variants"> m_kVariants;  // 0x8
    xp2::Type<"GameCore::Message::Handle"> m_homeCityDestroyed;  // 0x20
};

} // namespace xp2::GameCore::Unit
