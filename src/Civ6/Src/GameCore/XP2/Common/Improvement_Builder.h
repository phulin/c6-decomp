#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map::Improvement {

class Builder {
public:
    // XP2 declaration 0x2a39130
    void SetImprovementType(int iX, int iY, GameCore::ImprovementTypes eNewValue, GameCore::PlayerTypes eBuilder, GameCore::DirectionTypes eDirection, bool bFromCityTransfer);
    // XP2 declaration 0x2a39190
    void SetImprovementType(GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eNewValue, GameCore::PlayerTypes eBuilder, GameCore::DirectionTypes eDirection, bool bFromCityTransfer);
    // XP2 declaration 0x2a391d0
    void SetImprovementType(GameCore::Map::Plot::Instance * pkPlot, const GameCore::ImprovementInitializationParameters & kParams);
    // XP2 declaration 0x2a397f0
    static bool CanEverHave(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2a398f0
    bool CanHaveImprovement(const GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, bool ignoreOwnerAndRemovableFeatures) const;
    // XP2 declaration 0x2a3b270
    static bool CanBuildImprovement(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::UnitTypes unitType, bool builderExistsOrBuildable);
    // XP2 declaration 0x2a3b570
    bool SetDistrictType(int iX, int iY, GameCore::DistrictTypes eNewValue, GameCore::PlayerTypes eBuilder);
    // XP2 declaration 0x2a3b5b0
    bool SetDistrictType(GameCore::Map::Plot::Instance * pkPlot, GameCore::DistrictTypes eNewValue, GameCore::PlayerTypes eBuilder);
    void SetDistrictComplete(int, int, bool);
    void SetDistrictComplete(GameCore::Map::Plot::Instance *, bool);
    // XP2 declaration 0x2a3b780
    bool CanHaveDistrict(const GameCore::Map::Plot::Instance * pkPlot, GameCore::DistrictTypes eDistrict, GameCore::PlayerTypes ePlayer, bool ignoreOwner, bool ignoreRemovableFeatures, bool ignoreHarvestableResources, bool modifiedValidFeature, const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2a3c1f0
    bool SetWonderType(int iX, int iY, GameCore::BuildingTypes eNewValue, GameCore::PlayerTypes eBuilder);
    // XP2 declaration 0x2a3c230
    bool SetWonderType(GameCore::Map::Plot::Instance * pkPlot, GameCore::BuildingTypes eNewValue, GameCore::PlayerTypes eBuilder);
    // XP2 declaration 0x2a3c4e0
    bool CanHaveWonder(const GameCore::Map::Plot::Instance * pkPlot, GameCore::BuildingTypes eWonder, GameCore::PlayerTypes ePlayer, bool ignoreOwner, bool ignoreRemovableFeatures, bool ignoreHarvestableResources, bool ignoreAdjacentDistrictRequirement, bool modifiedValidFeature, const GameCore::City::Instance * pkCity) const;
    // XP2 declaration 0x2a39530
    void SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer);
    // XP2 declaration 0x2a39570
    void SetImprovementPillaged(GameCore::Map::Plot::Instance * pkPlot, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer);
    // XP2 declaration 0x2a3d000
    int GetNumImprovements(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) const;
    // XP2 declaration 0x2a3d0b0
    GameCore::ImprovementTypes GetBarbarianCampImprovement() const;
    // XP2 declaration 0x2a3d100
    bool RestoreVisualState();
    // XP2 declaration 0x2a39380
    bool RestoreVisualState(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2a3d210
    bool RestoreVisibility();
    // XP2 declaration 0x2a3d150
    bool RestoreVisibility(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2a3d260
    bool SwapVisibility(GameCore::PlayerTypes ePrevPlayer);
    // XP2 declaration 0x2a3afe0
    bool ValidAdjacentResource(const GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2a3a9d0
    bool ValidAdjacentTerrain(const GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2a3aae0
    bool InvalidAdjacentFeature(const GameCore::Map::Plot::Instance * pkPlot, GameCore::ImprovementTypes eImprovement) const;
    // XP2 declaration 0x2a3abc0
    bool ValidFeature(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement, GameCore::FeatureTypes eFeature) const;
};

} // namespace GameCore::Map::Improvement
