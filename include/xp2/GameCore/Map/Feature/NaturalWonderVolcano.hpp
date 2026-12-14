#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Feature/IVolcano.hpp"

namespace xp2::GameCore::Map::Feature {

class NaturalWonderVolcano : public GameCore::Map::Feature::IVolcano {
public:
    // XP2 declaration 0x2dd9810
    // XP2 declaration 0x2dd9a60
    virtual ~NaturalWonderVolcano();
    // XP2 declaration 0x2dd99d0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2dde7a0
    GameCore::Map::Feature::NaturalWonderVolcano & operator=(GameCore::Map::Feature::NaturalWonderVolcano &&);
    // XP2 declaration 0x2de22d0
    GameCore::Map::Feature::NaturalWonderVolcano & operator=(const GameCore::Map::Feature::NaturalWonderVolcano &);
private:
    GameCore::FeatureTypes m_eNaturalWonderVolcano;  // 0x8
    GameCore::Map::Feature::PlotIndexVector m_aPlotIndices;  // 0x10
    GameCore::Map::Feature::EruptionList m_aEruptions;  // 0x30
};

} // namespace xp2::GameCore::Map::Feature
