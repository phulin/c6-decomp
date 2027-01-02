#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacency_YieldChange.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_Adjacency.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedAdjacency.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Adjacency.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_BonusYieldChange.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_YieldChange.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include <algorithm>

#include <cstring>

#include <functional>

#include <vector>

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3e910
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, int x, int y, const GameCore::AI::AiMapChanges * changes) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(x, y);
    if (plot) {
        return GetYieldFrom(district, yield, plot, changes);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ea20
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc, const GameCore::AI::AiMapChanges * changes) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(loc);
    if (plot) {
        return GetYieldFrom(district, yield, plot, changes);
    }
    return 0;
}

// Linux XP2 RVA 0x2a3e980
int Yields::GetYieldFrom(GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    if (district != static_cast<GameCore::DistrictTypes>(-1) && plot) {
        const GameCore::PlayerTypes owner = plot->GetCityAttributes().GetPlayer();
        if (owner != static_cast<GameCore::PlayerTypes>(-1)) {
            return GetPlayerYieldFrom(owner, plot->GetCityAttributes().GetOwningCity().GetID(), district, yield, plot, changes);
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2a3ed90
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * contributions) const {
    if (!plot || improvement == static_cast<GameCore::ImprovementTypes>(-1)) {
        return 0;
    }
    const GameCore::PlayerTypes owner = plot->GetCityAttributes().GetPlayer();
    if (owner == static_cast<GameCore::PlayerTypes>(-1)) {
        return 0;
    }
    return GetPlayerYieldFrom(owner, improvement, yield, plot, contributions);
}

// Linux XP2 RVA 0x2a3ea80
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, GameCore::IDType cityID, GameCore::DistrictTypes district, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    int currentBonus = 0;
    const GameCore::Definition::District * const & districtDef =
        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district));
    if (!districtDef) return currentBonus;

    const auto & yieldChanges = districtDef->GetAdjacencyYieldChanges();
    for (const auto & change : yieldChanges) {
        currentBonus += GetPlayerYieldFrom(player, change->GetYieldChangeReference(), yield, plot, nullptr, nullptr);
    }

    if (GameCore::Player::Manager::Get().IsValid(player)) {
        const auto * pkCity = Context::Globals::GetPlayer(player).GetCities().Find(cityID);
        if (pkCity) {
            auto dynamicBonuses = pkCity->GetDynamicAdjacencyBonuses(district, yield);
            for (const auto & bonus : dynamicBonuses) {
                int thisBonus = 0;
                if (bonus.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && bonus.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                    thisBonus += GetYieldFrom(bonus.m_eTerrainType, bonus.m_iAmount, plot);
                }
                if (bonus.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && bonus.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                    thisBonus += GetYieldFrom(bonus.m_eFeatureType, bonus.m_iAmount, plot);
                }
                if (bonus.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && bonus.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && !bonus.m_bAdjacentDistrict && bonus.m_iAppeal < 0 && !bonus.m_bRiver) {
                    thisBonus += GetYieldFrom(bonus.m_eImprovementType, bonus.m_iAmount, plot);
                }
                if (plot->GetCityAttributes().GetPlayer() == player) {
                    if (bonus.m_bAdjacentDistrict) {
                        thisBonus += GetYieldFromAdjacentDistrict(bonus.m_iAmount, plot, changes);
                    }
                }
                if (bonus.m_iAppeal >= 0 && plot->GetAppeal() >= bonus.m_iAppeal) {
                    thisBonus += bonus.m_iAmount;
                }
                if (bonus.m_bRiver && plot->IsRiver()) {
                    thisBonus += bonus.m_iAmount;
                }
                if (bonus.m_iTilesRequired > 1) {
                    thisBonus /= bonus.m_iTilesRequired;
                }
                currentBonus += thisBonus;
            }
        }
    }
    return currentBonus;
}

// Linux XP2 RVA 0x2a3ee50
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, GameCore::Map::Improvement::Yields::YieldContributionsList * contributions) const {
    GameCore::FixedPoint currentBonus(0);
    (void)Context::Globals::GetMap();
    const GameCore::Definition::Improvement * const & improvementDef =
        GameCore::Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvement));
    if (!improvementDef) return 0;
    const auto & improvementYieldChanges = improvementDef->GetYieldChanges();
    for (const auto & improvementYield : improvementYieldChanges) {
        if (yield == static_cast<GameCore::YieldTypes>(-1)) {
            currentBonus += GameCore::AI::ValueManager::NormalizeYields(
                GameCore::FixedPoint(improvementYield->GetYieldChange()),
                static_cast<GameCore::YieldTypes>(improvementYield->GetYieldReference()->GetCollectionIndex()), nullptr);
        } else if (static_cast<unsigned int>(yield) == improvementYield->GetYieldReference()->GetCollectionIndex()) {
            currentBonus += GameCore::FixedPoint(improvementYield->GetYieldChange());
            break;
        }
    }

    const auto & yieldChanges = improvementDef->GetAdjacencyYieldChanges();
    for (const auto & change : yieldChanges) {
        std::vector<int> kPlots;
        currentBonus += GameCore::FixedPoint(GetPlayerYieldFrom(
            player, change->GetYieldChangeReference(), yield, plot, nullptr, contributions ? &kPlots : nullptr));
        if (contributions && kPlots.size() > 0) {
            contributions->push_back(YieldContributions());
            contributions->back().uiAdjacencyYieldChangeType = Utilities::MakeHash(change->GetYieldChangeId());
            contributions->back().kPlots = std::move(kPlots);
        }
    }

    if (contributions) {
        currentBonus += GetPlayerBonusYieldFromModifiers(improvement, plot, yield);
    }
    currentBonus += GetPlayerBonusTechYieldFrom(player, improvement, yield);
    currentBonus += GetPlayerBonusCivicYieldFrom(player, improvement, yield);
    return currentBonus.AsInt();
}

// Linux XP2 RVA 0x2a3f150
int Yields::GetPlayerYieldFrom(GameCore::PlayerTypes player, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange, GameCore::YieldTypes yield, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes, GameCore::Map::Improvement::Yields::PlotIndexArray * plotArray) const {
    if (yieldChange == nullptr || plot == nullptr) {
        return 0;
    }
    const auto & kResources = Definitions::GetResourceDefinitions();
    if (!IsBonusValid(player, yieldChange)) {
        return 0;
    }

    const auto & kPlayer = Context::Globals::GetPlayer(player);
    int totalBonus = 0;
    const int bonusValue = yieldChange->GetYieldChange();

    const auto * map = Context::Globals::GetMap();
    if (static_cast<YieldTypes>(yieldChange->GetYieldTypeReference()->GetCollectionIndex()) == yield || yield == YieldTypes::NO_YIELD) {
        FixedPoint currentBonus = 0;
        if (yieldChange->IsSelf()) {
            currentBonus += bonusValue;
        }

        if (yieldChange->IsAdjacentRiver() && plot->IsRiver()) {
            currentBonus += bonusValue;
            if (plotArray) {
                plotArray->push_back(plot->GetIndex());
            }
        }

        const PlotCoord kCenterLocation = plot->GetLocation();
        for (int i = 0; i < 6; ++i) {
            const auto * neighbor = map->GetAdjacentPlot(kCenterLocation, static_cast<DirectionTypes>(i));
            if (neighbor) {
                bool bPlotIsContributing = false;
                const ResourceTypes eResource = map->GetPlayerVisibility().GetRevealedResourceType(kPlayer.GetID(), neighbor->GetIndex());
                if (yieldChange->IsAdjacentSeaResource() && neighbor->IsWater() && eResource != ResourceTypes::NO_RESOURCE
                    && kResources.At(static_cast<uint>(eResource))->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (yieldChange->IsAdjacentResource() && eResource != ResourceTypes::NO_RESOURCE
                    && kResources.At(static_cast<uint>(eResource))->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (eResource != ResourceTypes::NO_RESOURCE
                    && strcmp(kResources.At(static_cast<uint>(eResource))->GetResourceClassType(), yieldChange->GetAdjacentResourceClass()) == 0) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (yieldChange->IsAdjacentWonder() && neighbor->GetCityAttributes().GetWonderType() != static_cast<BuildingTypes>(-1)
                    && neighbor->GetCityAttributes().IsWonderComplete()) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (yieldChange->IsOtherDistrictAdjacent() && neighbor->GetCityAttributes().GetPlayer() == player) {
                    const DistrictTypes eAdjacentDistrict = neighbor->GetCityAttributes().GetDistrictType();
                    if (eAdjacentDistrict != DistrictTypes::NO_DISTRICT) {
                        if (changes) {
                            // Linux XP2 RVA 0x2a41070
                            const auto plotChange = std::find_if(changes->begin(), changes->end(), [neighbor](const AI::AiMapChange & row) {
                                if (row.PlotIndex == neighbor->GetIndex()) return true;
                                return false;
                            });
                            if (plotChange != changes->end() && plotChange->AddedDistrict == eAdjacentDistrict) {
                                currentBonus += bonusValue;
                                bPlotIsContributing = true;
                            }
                        }
                        const auto & districts = Definitions::GetDistrictDefinitions();
                        if (!districts.At(static_cast<uint>(eAdjacentDistrict))->IsInternalOnly()) {
                            const IDType districtID = neighbor->GetCityAttributes().GetDistrict().GetID();
                            const auto * adjacentDistrict = kPlayer.GetDistricts().Find(districtID);
                            if (adjacentDistrict->IsComplete() && !adjacentDistrict->IsPillaged()) {
                                currentBonus += bonusValue;
                                bPlotIsContributing = true;
                            }
                        }
                    }
                }
                if (yieldChange->IsAdjacentNaturalWonder() && neighbor->IsNaturalWonder()) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (yieldChange->GetFeatureReference() != nullptr
                    && static_cast<FeatureTypes>(yieldChange->GetFeatureReference()->GetCollectionIndex()) == neighbor->GetFeatureType()) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (yieldChange->GetImprovementReference() != nullptr
                    && static_cast<ImprovementTypes>(yieldChange->GetImprovementReference()->GetCollectionIndex()) == neighbor->GetImprovementType()) {
                    if (!neighbor->IsImprovementPillaged()) {
                        currentBonus += bonusValue;
                    }
                    bPlotIsContributing = true;
                }
                if (yieldChange->GetTerrainReference() != nullptr
                    && static_cast<TerrainTypes>(yieldChange->GetTerrainReference()->GetCollectionIndex()) == neighbor->GetTerrainType()) {
                    currentBonus += bonusValue;
                    bPlotIsContributing = true;
                }
                if (yieldChange->GetDistrictReference() != nullptr) {
                    if (changes && changes->size() > 0) {
                        // Linux XP2 RVA 0x2a41090
                        const auto plotChange = std::find_if(changes->begin(), changes->end(), [neighbor](const AI::AiMapChange & row) {
                            if (row.PlotIndex == neighbor->GetIndex()) return true;
                            return false;
                        });
                        if (plotChange != changes->end()
                            && plotChange->AddedDistrict == static_cast<DistrictTypes>(yieldChange->GetDistrictReference()->GetCollectionIndex())) {
                            currentBonus += bonusValue;
                            bPlotIsContributing = true;
                        }
                    } else if (static_cast<DistrictTypes>(yieldChange->GetDistrictReference()->GetCollectionIndex()) == neighbor->GetCityAttributes().GetDistrictType()
                        && neighbor->GetCityAttributes().IsDistrictComplete() && !neighbor->GetCityAttributes().IsDistrictPillaged()) {
                        currentBonus += bonusValue;
                        bPlotIsContributing = true;
                    }
                }
                if (bPlotIsContributing && plotArray) {
                    plotArray->push_back(neighbor->GetIndex());
                }
            }
        }
        if (yieldChange->GetTilesRequired() > 1) {
            currentBonus /= yieldChange->GetTilesRequired();
        }
        if (yield == YieldTypes::NO_YIELD) {
            currentBonus = AI::ValueManager::NormalizeYields(currentBonus, yield, nullptr);
        }
        totalBonus += currentBonus.AsInt();
    }
    return totalBonus;
}

// Linux XP2 RVA 0x2a40190
GameCore::AdjacencyBonusTypes Yields::GetAdjacencyBonusType(GameCore::PlayerTypes player, GameCore::IDType cityID, GameCore::DistrictTypes district, const GameCore::Map::Plot::Instance * plot, GameCore::DirectionTypes direction, int & subtype) const {
    using Bonus = GameCore::AdjacencyBonusTypes;
    const auto & playerInstance = Context::Globals::GetPlayer(player);
    const auto & resources = GameCore::Definitions::GetResourceDefinitions();
    const auto & districtDefinition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district));
    if (!districtDefinition) {
        return Bonus::NO_ADJACENCY;
    }

    const auto & adjacency = districtDefinition->GetAdjacencyYieldChanges();
    for (const auto & change : adjacency) {
        const auto * row = change->GetYieldChangeReference();
        if (!row || !IsBonusValid(player, row)) {
            continue;
        }

        const auto resource = Context::Globals::GetMap()->GetPlayerVisibility().GetRevealedResourceType(player, plot->GetIndex());
        if (row->IsAdjacentSeaResource() && plot->IsWater() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                return Bonus::ADJACENCY_SEA_RESOURCE;
            }
        }
        if (row->IsAdjacentResource() && resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (resourceDefinition->GetResourceClassTypeHash() != Utilities::MakeHash("RESOURCECLASS_ARTIFACT")) {
                return Bonus::ADJACENCY_RESOURCE;
            }
        }
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            const auto * resourceDefinition = resources.At(static_cast<unsigned int>(resource));
            if (std::strcmp(resourceDefinition->GetResourceClassType(), row->GetAdjacentResourceClass()) == 0) {
                return Bonus::ADJACENCY_RESOURCE_CLASS;
            }
        }

        if (row->IsOtherDistrictAdjacent() && plot->GetCityAttributes().GetPlayer() == player) {
            const auto type = plot->GetCityAttributes().GetDistrictType();
            if (type != static_cast<GameCore::DistrictTypes>(-1)) {
                const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(type));
                if (!definition->IsInternalOnly()) {
                    const auto districtID = plot->GetCityAttributes().GetDistrict().GetID();
                    const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                    if (districtInstance->IsComplete() && !districtInstance->IsPillaged()) {
                        subtype = static_cast<int>(type);
                        return Bonus::ADJACENCY_DISTRICT;
                    }
                }
            }
        }
        if (row->IsAdjacentNaturalWonder() && plot->IsNaturalWonder()) {
            return Bonus::ADJACENCY_NATURAL_WONDER;
        }
        if (row->GetFeatureReference()
            && row->GetFeatureReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetFeatureType())) {
            subtype = static_cast<int>(plot->GetFeatureType());
            return Bonus::ADJACENCY_FEATURE;
        }
        if (row->GetImprovementReference()
            && row->GetImprovementReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetImprovementType())
            && !plot->IsImprovementPillaged()) {
            subtype = static_cast<int>(plot->GetImprovementType());
            return Bonus::ADJACENCY_IMPROVEMENT;
        }
        if (row->GetTerrainReference()
            && row->GetTerrainReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetTerrainType())) {
            subtype = static_cast<int>(plot->GetTerrainType());
            return Bonus::ADJACENCY_TERRAIN;
        }
        if (row->GetDistrictReference()
            && row->GetDistrictReference()->GetCollectionIndex() == static_cast<unsigned int>(plot->GetCityAttributes().GetDistrictType())) {
            subtype = static_cast<int>(plot->GetCityAttributes().GetDistrictType());
            const auto & districts = GameCore::Definitions::GetDistrictDefinitions();
            return districts.At(static_cast<unsigned int>(subtype))->IsInternalOnly()
                ? Bonus::ADJACENCY_WONDER : Bonus::ADJACENCY_DISTRICT;
        }
        if (row->IsAdjacentRiver()) {
            const int directionValue = static_cast<int>(direction);
            const int opposite = directionValue > 2 ? directionValue - 3 : directionValue + 3;
            const auto * across = Context::Globals::GetMap()->GetAdjacentPlot(plot->GetX(), plot->GetY(),
                static_cast<GameCore::DirectionTypes>(opposite));
            if (across && across->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(
                    across->GetLocation(), plot->GetLocation()))) return Bonus::ADJACENCY_RIVER;
        }
    }

    if (GameCore::Player::Manager::Get().IsValid(player)) {
        auto * city = Context::Globals::GetPlayer(player).GetCities().Find(cityID);
        if (city) {
            auto bonuses = city->GetDynamicAdjacencyBonuses(district, static_cast<GameCore::YieldTypes>(-1));
            for (auto & row : bonuses) {
                if (row.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && row.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetTerrainType() == row.m_eTerrainType) {
                        subtype = static_cast<int>(plot->GetTerrainType());
                        return Bonus::ADJACENCY_TERRAIN;
                    }
                }
                if (row.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && row.m_eImprovementType == static_cast<GameCore::ImprovementTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetFeatureType() == row.m_eFeatureType) {
                        subtype = static_cast<int>(plot->GetFeatureType());
                        return Bonus::ADJACENCY_FEATURE;
                    }
                }
                if (row.m_eTerrainType == static_cast<GameCore::TerrainTypes>(-1)
                    && row.m_eFeatureType == static_cast<GameCore::FeatureTypes>(-1)
                    && !row.m_bAdjacentDistrict && row.m_iAppeal < 0 && !row.m_bRiver) {
                    if (plot->GetImprovementType() == row.m_eImprovementType) {
                        subtype = static_cast<int>(plot->GetImprovementType());
                        return Bonus::ADJACENCY_IMPROVEMENT;
                    }
                }
                if (row.m_bRiver) {
                    const int directionValue = static_cast<int>(direction);
                    const int opposite = directionValue > 2 ? directionValue - 3 : directionValue + 3;
                    const auto * across = Context::Globals::GetMap()->GetAdjacentPlot(plot->GetX(), plot->GetY(),
                        static_cast<GameCore::DirectionTypes>(opposite));
                    if (across && across->IsRiverCrossing(Context::Globals::GetMap()->GetDirectionToPlot(
                            across->GetLocation(), plot->GetLocation()))) return Bonus::ADJACENCY_RIVER;
                }
                const auto type = plot->GetCityAttributes().GetDistrictType();
                if (plot->GetCityAttributes().GetPlayer() == player) {
                    if (row.m_bAdjacentDistrict && type != static_cast<GameCore::DistrictTypes>(-1)) {
                        const auto * definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(type));
                        if (!definition->IsInternalOnly()) {
                            const auto districtID = plot->GetCityAttributes().GetDistrict().GetID();
                            const auto * districtInstance = playerInstance.GetDistricts().Find(districtID);
                            if (districtInstance->IsComplete()) {
                                subtype = static_cast<int>(type);
                                return Bonus::ADJACENCY_DISTRICT;
                            }
                        }
                    }
                }
            }
        }
    }
    return Bonus::NO_ADJACENCY;
}

// Linux XP2 RVA 0x2a3fa50
int Yields::GetYieldFrom(GameCore::FeatureTypes feature, int amount, const GameCore::Map::Plot::Instance * plot) const {
    int total = 0;
    auto * map = Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && feature != static_cast<GameCore::FeatureTypes>(-1) && feature == adjacent->GetFeatureType()) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3f9c0
int Yields::GetYieldFrom(GameCore::TerrainTypes terrain, int amount, const GameCore::Map::Plot::Instance * plot) const {
    int total = 0;
    auto * map = Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && terrain != static_cast<GameCore::TerrainTypes>(-1) && terrain == adjacent->GetTerrainType()) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fae0
int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, int amount, const GameCore::Map::Plot::Instance * plot) const {
    int total = 0;
    auto * map = Context::Globals::GetMap();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacent = map->GetAdjacentPlot(plot->GetLocation(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacent && improvement != static_cast<GameCore::ImprovementTypes>(-1) && improvement == adjacent->GetImprovementType()) {
            total += amount;
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fb70
int Yields::GetYieldFromAdjacentDistrict(int amount, const GameCore::Map::Plot::Instance * plot, const GameCore::AI::AiMapChanges * changes) const {
    int total = 0;
    const auto player = plot ? plot->GetCityAttributes().GetPlayer() : static_cast<GameCore::PlayerTypes>(-1);
    auto & players = GameCore::Player::Manager::Get();
    if (!players.IsValid(player)) {
        return total;
    }
    (void)Context::Globals::GetPlayer(plot->GetCityAttributes().GetPlayer());
    auto * map = Context::Globals::GetMap();
    // Linux XP2 RVA 0x2a41190
    const auto callback = [player, amount, changes, &total](const GameCore::Map::Plot::Instance * adjacent) {
        if (changes) {
            // Linux XP2 RVA 0x2a41270
            auto it = std::find_if(changes->begin(), changes->end(), [adjacent](const GameCore::AI::AiMapChange & change) {
                return change.PlotIndex == adjacent->GetIndex();
            });
            if (it != changes->end() && it->AddedDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
                total += amount;
                return;
            }
        }
        const auto districtID = adjacent->GetCityAttributes().GetDistrict();
        const auto * district = GameCore::City::CManager::GetDistrict(districtID);
        if (district && district->GetOwner() == player && district->IsComplete()
            && !district->GetDefinition()->IsInternalOnly()) {
            total += amount;
        }
    };
    map->IterateRing(plot, 1, callback);
    return total;
}

// Linux XP2 RVA 0x2a3ff50
bool Yields::IsBonusValid(GameCore::PlayerTypes player, const GameCore::Definition::Adjacency_YieldChangeReference yieldChange) const {
    if (!yieldChange) {
        return false;
    }
    const auto & owner = Context::Globals::GetPlayer(player);
    if (yieldChange->GetYieldChange() == 0) {
        return false;
    }
    bool bCivicValid = true;
    const GameCore::Definition::Civic * const prereqCivic = yieldChange->GetPrereqCivicReference();
    if (prereqCivic) {
        const auto eCivic = static_cast<GameCore::CivicTypes>(prereqCivic->GetCollectionIndex());
        bCivicValid = owner.GetCulture().HasCivic(eCivic);
    }
    if (bCivicValid) {
        const GameCore::Definition::Civic * const obsoleteCivic = yieldChange->GetObsoleteCivicReference();
        if (obsoleteCivic) {
            const auto eCivic = static_cast<GameCore::CivicTypes>(obsoleteCivic->GetCollectionIndex());
            bCivicValid = !owner.GetCulture().HasCivic(eCivic);
        }
    }
    if (!bCivicValid) {
        return false;
    }

    bool bTechValid = true;
    const GameCore::Definition::Technology * const prereqTech = yieldChange->GetPrereqTechReference();
    if (prereqTech) {
        const auto eTech = static_cast<GameCore::TechTypes>(prereqTech->GetCollectionIndex());
        bTechValid = owner.GetTechs().HasTech(eTech);
    }
    if (bTechValid) {
        const GameCore::Definition::Technology * const obsoleteTech = yieldChange->GetObsoleteTechReference();
        if (obsoleteTech) {
            const auto eTech = static_cast<GameCore::TechTypes>(obsoleteTech->GetCollectionIndex());
            bTechValid = !owner.GetTechs().HasTech(eTech);
        }
    }
    if (!bTechValid) {
        return false;
    }

    const auto & exclusions = GameCore::Definitions::GetExcludedAdjacencyDefinitions();
    for (GameCore::Definition::ExcludedAdjacency * const & exclusion : exclusions) {
        if (std::strcmp(exclusion->GetYieldChangeId(), yieldChange->GetID()) != 0) {
            continue;
        }
        const auto * trait = exclusion->GetTraitReference();
        const auto & configuration = Context::Globals::GetContext()->GetConfiguration();
        const auto & playerConfig = configuration.GetPlayerConfiguration(static_cast<unsigned int>(owner.GetID()));
        const auto civilizationID = playerConfig.GetCivilizationTypeID();
        const auto& civilizationDefinitions = GameCore::Definitions::GetCivilizationDefinitions();
        const auto * civilization = civilizationDefinitions.Find(static_cast<unsigned int>(civilizationID));
        if (!civilization || civilization->GetTraitCollection().Contains(trait)) {
            return false;
        }
        const auto & leaderConfig = configuration.GetPlayerConfiguration(static_cast<unsigned int>(owner.GetID()));
        const auto leaderID = leaderConfig.GetLeaderTypeID();
        const auto & leaderDefinitions = GameCore::Definitions::GetLeaderDefinitions();
        const auto * leader = leaderDefinitions.Find(static_cast<unsigned int>(leaderID));
        if (!leader || leader->GetTraitCollection().Contains(trait)) {
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a3fc60
GameCore::FixedPoint Yields::GetPlayerBonusYieldFromModifiers(GameCore::ImprovementTypes improvement, const GameCore::Map::Plot::Instance * plot, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint total(0);
    auto * game = Context::Globals::GetGame();
    if (game) {
        auto * effects = game->GetGameEffects();
        if (effects) {
            auto & plotYields = effects->GetPlotYields();
            const auto cityID = plot->GetCityAttributes().GetOwningCity();
            const auto * city = GameCore::City::CManager::GetCity(cityID);
            const unsigned int handle = plotYields.AddPlotYields(plot, city, improvement);
            const auto * data = plotYields.GetPlotYields(handle);
            total += GameCore::FixedPoint(data->GetPlotYield(yield));
            plotYields.RemovePlotYields(handle);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a3fd30
GameCore::FixedPoint Yields::GetPlayerBonusTechYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint currentBonus(0);

    if (GameCore::Player::Manager::Get().IsValid(player)) {
        const auto * pkPlayer = &GameCore::Context::Globals::GetPlayer(player);
        if (pkPlayer) {
            const auto & kPlayerTechs = pkPlayer->GetTechs();
            const auto * improvementDef = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(improvement));
            if (improvementDef) {
                for (const auto & change : improvementDef->GetBonusYieldChanges()) {
                    if (change) {
                        const auto * const yieldReference = change->GetYieldReference();
                        if (yieldReference && yieldReference->GetCollectionIndex() == static_cast<unsigned int>(yield)) {
                            const auto * const prereqRef = change->GetPrereqTechReference();
                            if (prereqRef && kPlayerTechs.HasTech(static_cast<GameCore::TechTypes>(prereqRef->GetCollectionIndex()))) {
                                currentBonus += GameCore::FixedPoint(change->GetBonusYieldChange());
                            }
                        }
                    }
                }
            }
        }
    }
    return currentBonus;
}

// Linux XP2 RVA 0x2a3fe40
GameCore::FixedPoint Yields::GetPlayerBonusCivicYieldFrom(GameCore::PlayerTypes player, GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield) const {
    GameCore::FixedPoint currentBonus(0);

    if (GameCore::Player::Manager::Get().IsValid(player)) {
        const auto * pkPlayer = &GameCore::Context::Globals::GetPlayer(player);
        if (pkPlayer) {
            const auto & kPlayerCulture = pkPlayer->GetCulture();
            const auto * improvementDef = GameCore::Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(improvement));
            if (improvementDef) {
                for (const auto & change : improvementDef->GetBonusYieldChanges()) {
                    if (change) {
                        const auto * const yieldReference = change->GetYieldReference();
                        if (yieldReference && yieldReference->GetCollectionIndex() == static_cast<unsigned int>(yield)) {
                            const auto * const prereqRef = change->GetPrereqCivicReference();
                            if (prereqRef && kPlayerCulture.HasCivic(static_cast<GameCore::CivicTypes>(prereqRef->GetCollectionIndex()))) {
                                currentBonus += GameCore::FixedPoint(change->GetBonusYieldChange());
                            }
                        }
                    }
                }
            }
        }
    }
    return currentBonus;
}

int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, int x, int y) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(x, y);
    if (plot) {
        return GetYieldFrom(improvement, yield, plot, nullptr);
    }
    return 0;
}

int Yields::GetYieldFrom(GameCore::ImprovementTypes improvement, GameCore::YieldTypes yield, const GameCore::PlotCoord & loc) const {
    const auto * map = Context::Globals::GetMap();
    const auto * plot = map->GetPlot(loc);
    return plot ? GetYieldFrom(improvement, yield, plot, nullptr) : 0;
}

} // namespace GameCore::Map::Improvement
