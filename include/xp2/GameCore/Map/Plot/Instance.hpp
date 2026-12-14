#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Map/Plot/IInstance.hpp"

namespace xp2::GameCore::Map::Plot {

class Instance : public GameCore::Map::Plot::IInstance {
public:
    // XP2 declaration 0x2a4a020
    GameCore::Map::Plot::Instance & operator=(const GameCore::Map::Plot::Instance &);
    // XP2 declaration 0x2bc84a0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x2bc8d20
    // XP2 declaration 0x2bc8d50
    virtual ~Instance();
    // XP2 declaration 0x2bcaa50
    const GameCore::Map::Route::Instance GetRoute() const;
    // XP2 declaration 0x2bcaa70
    GameCore::Map::Route::Instance EditRoute();
    // XP2 declaration 0x2bcaa90
    int GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2cc9890
    GameCore::Map::Plot::PlotID GetComponentID() const;
    // XP2 declaration 0x2d66fb0
    GameCore::EraTypes GetRouteEra() const;
private:
    GameCore::Map::Area::Instance * m_pkArea;  // 0x8
    GameCore::Map::Landmass::Instance * m_pkLandmass;  // 0x10
    GameCore::Map::Region::Instance * m_pkRegion;  // 0x18
    xp2::Type<"GameCore::Map::Plot::Instance::PropertyMapType"> * m_pkProperties;  // 0x20
    GameCore::Map::Plot::Reflection::Constants1 m_kConstants;  // 0x28
    GameCore::Map::Plot::Reflection::Variants1 m_kVariants;  // 0x3c
    uint16_t m_iCityAttributeIndex;  // 0x4e
};

} // namespace xp2::GameCore::Map::Plot
