#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::Map { class IInstance; }
namespace GameCore::Player { class CityID; }
namespace GameCore { struct PlotCoord; }

#include "FAutoVariable.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CoastalLowlandTypes.hpp"
#include "GameCore/Map/Terrain/CoastalLowland.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandList.hpp"

namespace GameCore::Map::Terrain {

class CoastalLowlandDataModel {
    using ParentType = GameCore::Map::IInstance;
    using PlotArray = eastl::vector<int, eastl::allocator>;
    using CityLowlandsEnumerator = std::function<void (GameCore::PlotCoord)>;
    using BuildingTypesArray = eastl::vector<GameCore::BuildingTypes, eastl::allocator>;
protected:
    GameCore::Map::Terrain::CoastalLowlandDataModel::BuildingTypesArray m_aFloodProtectionBuildingTypes;
    GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * m_pkParent;
    FAutoVariable<eastl::vector<GameCore::Map::Terrain::CoastalLowland, eastl::allocator>, GameCore::Map::Terrain::CoastalLowlandDataModel> m_aCoastalLowlands;
public:
    // XP2 declaration 0x2dedbd0
    CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent);
    // XP2 declaration 0x2df1ec0
    const GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & GetParent() const;
    GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType & EditParent();
    // XP2 declaration 0x2dedd70
    const GameCore::Map::Terrain::CoastalLowland * GetCoastalLowLand(int iPlotIndex) const;
    // XP2 declaration 0x2deddc0
    GameCore::CoastalLowlandTypes GetCoastalLowlandType(int iPlotIndex) const;
    // XP2 declaration 0x2dedde0
    bool IsFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2dede00
    bool IsSubmerged(int iPlotIndex) const;
    // XP2 declaration 0x2dede20
    bool IsProtected(int iPlotIndex) const;
    // XP2 declaration 0x2dede40
    void GetProtectedPlots(GameCore::Map::Terrain::CoastalLowlandDataModel::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const;
    // XP2 declaration 0x2dedf30
    bool HasFloodProtection(const GameCore::Player::CityID & kCityID, GameCore::BuildingTypes * pProtectingBuilding, int * piProgress) const;
    // XP2 declaration 0x2dee130
    bool HasFloodProtectionAt(const GameCore::Player::CityID & kCityID, const GameCore::PlotCoord & kLocation, GameCore::BuildingTypes * pProtectingBuilding, int * piProgress) const;
    // XP2 declaration 0x2dee1e0
    void EnumerateCityCoastalLowlands(const GameCore::Player::CityID & kCityID, GameCore::Map::Terrain::CoastalLowlandDataModel::CityLowlandsEnumerator kEnumerator) const;
    // XP2 declaration 0x2df2700
    const GameCore::Map::Terrain::CoastalLowlandList & GetList() const;
protected:
    // XP2 declaration 0x2dedcd0
    CoastalLowlandDataModel(GameCore::Map::Terrain::CoastalLowlandDataModel::ParentType * pkParent, FAutoArchive & kParentArchive);
    // XP2 declaration 0x2dedc20
    void Initialize();
};

} // namespace GameCore::Map::Terrain
