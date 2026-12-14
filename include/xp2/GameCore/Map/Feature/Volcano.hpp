#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Feature/IVolcano.hpp"

namespace xp2::GameCore::Map::Feature {

class Volcano : public GameCore::Map::Feature::IVolcano {
public:
    // XP2 declaration 0x2dd9430
    // XP2 declaration 0x2dd9a20
    virtual ~Volcano();
    // XP2 declaration 0x2dd9940
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2ddd1c0
    GameCore::Map::Feature::Volcano & operator=(GameCore::Map::Feature::Volcano &&);
    // XP2 declaration 0x2de2e00
    GameCore::Map::Feature::Volcano & operator=(const GameCore::Map::Feature::Volcano &);
private:
    GameCore::NamedVolcanoTypes m_eVolcano;  // 0x8
    int m_iPlotIndex;  // 0xc
    unsigned int m_uiDiscoveringCivHash;  // 0x10
    int m_iTurnActive;  // 0x14
    String::Basic m_szCustomName;  // 0x18
    GameCore::Map::Feature::EruptionList m_aEruptions;  // 0x20
    GameCore::Map::Feature::PlotIndexVector m_affectedPlots;  // 0x40
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_eruptionPeriodsBySeverity;  // 0x60
    xp2::Type<"eastl::vector<FixedPointT<8>, eastl::allocator>"> m_eruptionChanceBySeverity;  // 0x80
};

} // namespace xp2::GameCore::Map::Feature
