#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Player {

class FeatureUnlock {
public:
    FeatureUnlock();
    // XP2 declaration 0x2a81be0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;

    bool operator==(const FeatureUnlock&) const = default;

    GameCore::FeatureTypes m_eFeature;  // 0x0
    GameCore::CivicTypes m_eCivic;  // 0x4
};

} // namespace GameCore::Player
