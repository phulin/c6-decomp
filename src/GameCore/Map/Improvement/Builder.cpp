#include "GameCore/Map/Plot/RiverAccess.inl"
#include "GameCore/Definition/ImprovementBuild.inl"
#include "GameCore/Definition/Improvement_ValidBuildUnit.inl"
#include "GameCore/Definition/Improvement_XP2.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/ImprovementReference.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderReference.hpp"
#include "GameCore/Definition/TraitReference.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentTerrain.hpp"
#include "GameCore/Definition/Improvement_InvalidAdjacentFeature.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Improvement_ValidBuildUnit.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "String/BasicT.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Improvement_ValidAdjacentResource.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include <algorithm>
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_XP2.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Improvement_ValidTerrain.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Improvements.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "au/GameCore/Map/Improvement/Builder.cpp.h"

namespace GameCore::Map::Improvement {

static void DestroyDistrict(const GameCore::PlotCoord& kLocation) {
    auto* district = GameCore::City::CManager::EditDistrictAt(kLocation);
    if (!district) return;
    auto* city = district->EditCity();
    if (!city) return;
    city->EditDistricts().Destroy(district);
}

// Linux XP2 RVA 0x2a391d0
void Builder::SetImprovementType(GameCore::Map::Plot::Instance* pkPlot,
                                 const GameCore::ImprovementInitializationParameters& kParams) {
    if (!pkPlot) return;
    auto& signals = Context::Globals::GetGame()->GetSignals();
    auto improvement = pkPlot->EditImprovement();
    const auto oldType = improvement.GetType();
    if (oldType == kParams.m_eType) return;
    auto* area = pkPlot->GetArea();
    if (oldType != static_cast<GameCore::ImprovementTypes>(-1)) {
        const bool pillaged = improvement.IsPillaged();
        if (area) area->ChangeImprovementCount(oldType, -1);
        const auto previousOwner = pkPlot->GetImprovementOwner();
        pkPlot->SetImprovementOwner(static_cast<GameCore::PlayerTypes>(-1));
        pkPlot->m_kVariants.m_eImprovementType = static_cast<int16>(-1);
        pkPlot->m_kVariants.m_bImprovementPillaged = false;
        signals.OnImprovementDestroyed.Dispatch(pkPlot, previousOwner, oldType, pillaged);
        if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled())
            Reporting::Event::Send(0xb1a27578, pkPlot->GetLocation(),
                                  static_cast<int>(previousOwner));
    }
    pkPlot->m_kVariants.m_eImprovementType = static_cast<int16>(kParams.m_eType);
    pkPlot->m_kVariants.m_bImprovementPillaged = false;
    if (kParams.m_eType == static_cast<GameCore::ImprovementTypes>(-1)) return;
    improvement.SetDirection(kParams.m_eDirection, true);
    Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(kParams.m_eType));
    if (area) area->ChangeImprovementCount(kParams.m_eType, 1);
    if (pkPlot->GetImprovementOwner() != kParams.m_eBuilder)
        pkPlot->SetImprovementOwner(kParams.m_eBuilder);
    signals.OnImprovementConstructed.Dispatch(pkPlot, kParams);
    RestoreVisualState(pkPlot);
    GameCore::Game::Economic::Manager::Edit().CalculateResourceMonopolies();
}

// Linux XP2 RVA 0x2a39570
void Builder::SetImprovementPillaged(GameCore::Map::Plot::Instance* pkPlot, bool bPillaged,
                                     GameCore::PlayerTypes ePillagingPlayer) {
    if (!pkPlot) return;
    const bool oldPillaged = pkPlot->IsImprovementPillaged();
    if (oldPillaged == bPillaged || pkPlot->IsImpassable()) return;
    GameCore::Game::Instance* game = Context::Globals::GetGame();
    GameCore::Game::Signals& gameSignals = game->GetSignals();
    pkPlot->m_kVariants.m_bImprovementPillaged = bPillaged;
    if (bPillaged) {
        gameSignals.OnImprovementPillaged.Dispatch(pkPlot, pkPlot->GetImprovementType());
        if (pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
            ePillagingPlayer != static_cast<GameCore::PlayerTypes>(-1)) {
            auto& player = Context::Globals::GetPlayer(ePillagingPlayer);
            const auto* improvement = Definitions::GetImprovementDefinitions().At(
                static_cast<unsigned int>(pkPlot->GetImprovementType()));
            const auto owningCity = pkPlot->GetCityAttributes().GetOwningCity();
            auto* city = City::CManager::GetCity(owningCity);
            if (improvement && city) {
                Localization::String message = Localization::Lookup("LOC_NOTIFICATION_IMPROVEMENT_PILLAGED_MESSAGE");
                Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_IMPROVEMENT_PILLAGED_SUMMARY");
                summary << improvement->GetName();
                summary << city->GetName();
                summary << player.GetCivilizationDescription();
                Reporting::Notification::Send(pkPlot->GetOwner(),
                    0x0cfc1e1c, pkPlot->GetLocation(), message, summary);
            }
        }
    } else {
        gameSignals.OnImprovementRepaired.Dispatch(pkPlot, pkPlot->GetImprovementType());
    }
    auto& visibility = Context::Globals::GetPlayerVisibility();
    if (!visibility.AreVisibilityUpdateMessagesDisabled()) {
        Reporting::Event::Send(0x30ae2a3d, pkPlot->GetLocation());
        Rules::Appeal::Get().Update(pkPlot->GetLocation());
    }
}

// Linux XP2 RVA 0x2a39130
void Builder::SetImprovementType(int iX, int iY, GameCore::ImprovementTypes eNewValue,
                                 GameCore::PlayerTypes eBuilder, GameCore::DirectionTypes eDirection,
                                 bool bFromCityTransfer) {
    SetImprovementType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eBuilder, eDirection,
                       bFromCityTransfer);
}

// Linux XP2 RVA 0x2a39190
void Builder::SetImprovementType(GameCore::Map::Plot::Instance* pkPlot,
                                 GameCore::ImprovementTypes eNewValue, GameCore::PlayerTypes eBuilder,
                                 GameCore::DirectionTypes eDirection, bool bFromCityTransfer) {
    const GameCore::ImprovementInitializationParameters kParams(eNewValue, eBuilder, eDirection, bFromCityTransfer);
    SetImprovementType(pkPlot, kParams);
}

// Linux XP2 RVA 0x2a398f0
bool Builder::CanHaveImprovement(const GameCore::Map::Plot::Instance* pkPlot,
                                 GameCore::ImprovementTypes eImprovement,
                                 GameCore::PlayerTypes ePlayer,
                                 bool ignoreOwnerAndRemovableFeatures) const {
    const auto* pkImprovementDefinition = Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned int>(eImprovement));
    if (!pkImprovementDefinition) return false;
    const auto* improvementDef = Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned int>(eImprovement));

    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        auto* pkPlayer = &Context::Globals::GetPlayer(ePlayer);
        bool bFreePass = pkPlayer->GetSpecialAllowedImprovement(eImprovement);
        if (!bFreePass) {
            const auto* pkCity = City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) bFreePass = pkCity->GetCityAllowedImprovement(eImprovement);
        }
        if (!bFreePass && !CanEverHave(eImprovement, ePlayer)) return false;
    }

    if (pkPlot->IsCity()) return false;
    if (GameCore::Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
    if (GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex())) return false;

    if (!improvementDef->IsSameAdjacentValid()) {
        bool hasSameAdjacentImprovement = false;
        const auto* pMap = Context::Globals::GetMap();
        // Linux XP2 RVA 0x2a3d530
        const auto sameAdjacentImprovement = [&hasSameAdjacentImprovement, eImprovement](
                const GameCore::Map::Plot::Instance* adjacent) {
            if (adjacent) hasSameAdjacentImprovement |= adjacent->GetImprovementType() == eImprovement;
        };
        pMap->IterateNeighbors(pkPlot, 1, sameAdjacentImprovement);
        if (hasSameAdjacentImprovement) return false;
    }

    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1) && !ignoreOwnerAndRemovableFeatures) {
        bool bMyTerritory = false;
        bool bNeutralTerritory = false;
        bool bFriendlyTerritory = false;
        if (pkPlot->GetOwner() == ePlayer) {
            bMyTerritory = true;
        } else if (pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            const auto& kPlotOwner = Context::Globals::GetPlayer(pkPlot->GetOwner());
            if (kPlotOwner.GetInfluence().GetSuzerain() == ePlayer) bFriendlyTerritory = true;
        } else {
            bNeutralTerritory = true;
        }
        if (improvementDef->IsCanBuildOutsideTerritory()) {
            if (!bMyTerritory && !bNeutralTerritory) return false;
        } else if (!bMyTerritory && !bFriendlyTerritory && !improvementDef->IsOnlyOpenBorders()) {
            return false;
        }
    }

    if (!ignoreOwnerAndRemovableFeatures && improvementDef->IsOnlyOpenBorders()) {
        if (pkPlot->GetOwner() != ePlayer && ePlayer != static_cast<GameCore::PlayerTypes>(-1) &&
            pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
            auto* pkPlayer = &Context::Globals::GetPlayer(ePlayer);
            if (!pkPlayer->GetDiplomacy().HasOpenBordersFrom(pkPlot->GetOwner())) return false;
        } else {
            return false;
        }
    }
    if ((ignoreOwnerAndRemovableFeatures && pkPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) ||
        pkPlot->GetOwner() == ePlayer) {
        if (improvementDef->IsBuildOnFrontier() && !pkPlot->IsAdjacentNotOwnedByPlayer(ePlayer)) return false;
    }

    if (improvementDef->IsBuildInLine()) {
        const int adjacentCount = pkPlot->GetCountImprovementsAdjacent(eImprovement);
        if (adjacentCount > 2) return false;
        if (adjacentCount > 0) {
            const auto* map = Context::Globals::GetMap();
            const GameCore::Map::Plot::Instance* firstAdjacent = nullptr;
            for (int i = 0; i < 6; ++i) {
                const auto* adjacent = map->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(i));
                if (adjacent) {
                    if (adjacent->GetImprovementType() == eImprovement) {
                        if (adjacent->GetCountImprovementsAdjacent(eImprovement) > 1) return false;
                        if (firstAdjacent) {
                            if (firstAdjacent->IsAdjacent(adjacent)) return false;
                        } else {
                            firstAdjacent = adjacent;
                        }
                    }
                }
            }
        }
    }

    if (pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsCanyon()) {
        const auto* improvementXP2 = Definitions::GetImprovement_XP2Definitions().Find(
            improvementDef->GetImprovementTypeHash());
        // XP2 retries this getter when its first answer is false.
        if (!improvementXP2 || (!improvementXP2->IsBuildOnAdjacentPlot() &&
                                !improvementXP2->IsBuildOnAdjacentPlot())) return false;
    }
    if (pkPlot->IsNaturalWonder()) return false;
    const auto& attributes = pkPlot->GetCityAttributes();
    if (attributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) return false;
    if (pkImprovementDefinition->GetRequiresRiver() && !pkPlot->IsRiver()) return false;
    const auto& cityAttributes = City::CManager::GetAttributes(pkPlot);
    if (cityAttributes.GetWonderType() != static_cast<GameCore::BuildingTypes>(-1) &&
        cityAttributes.IsWonderComplete()) return false;

    if (!ignoreOwnerAndRemovableFeatures && pkPlot->GetImprovementType() == eImprovement) return false;
    if (!ignoreOwnerAndRemovableFeatures && pkPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
        const auto& kImprovementInfo = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
        const auto& kImprovementMODEinfo = Definitions::GetImprovement_MODEDefinitions().Find(kImprovementInfo->GetTypeHash());
        if (!kImprovementMODEinfo) return false;
        if (!kImprovementMODEinfo->IsIndustry() && !kImprovementMODEinfo->IsCorporation()) return false;
    }
    if (pkImprovementDefinition->GetMinimumAppeal().IsValid()) {
        int iMinAppeal = pkImprovementDefinition->GetMinimumAppeal().Get();
        if (pkPlot->GetAppeal() < iMinAppeal) return false;
    }
    if (pkImprovementDefinition->IsCoast() && !pkPlot->IsCoastalLand(-1)) return false;
    if (pkImprovementDefinition->IsNoAdjacentSpecialtyDistrict() &&
        pkPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
        bool hasAdjacentSpecialtyDistrict = false;
        const auto owner = pkPlot->GetOwner();
        const auto* pMap = Context::Globals::GetMap();
        // Linux XP2 RVA 0x2a3d620
        const auto adjacentSpecialtyDistrict = [&hasAdjacentSpecialtyDistrict, owner](
                const GameCore::Map::Plot::Instance* adjacent) {
            if (adjacent && adjacent->GetOwner() == owner &&
                adjacent->GetCityAttributes().IsDistrictComplete() &&
                GameCore::Rules::Economic::Get().IsSpecialtyDistrict(
                    adjacent->GetCityAttributes().GetDistrictType()))
                hasAdjacentSpecialtyDistrict = true;
        };
        pMap->IterateNeighbors(pkPlot, 1, adjacentSpecialtyDistrict);
        if (hasAdjacentSpecialtyDistrict) return false;
    }

    const auto& improvementModeCollection = Definitions::GetImprovement_MODEDefinitions();
    const auto& improvementModeDef = improvementModeCollection.Find(improvementDef->GetTypeHash());
    bool bSkipDomainCheck = false;
    if (improvementModeDef && GameCore::Game::Economic::Manager::Edit().IsAllowedToUse(ePlayer)) {
        if (improvementModeDef->IsIndustry() || improvementModeDef->IsCorporation()) bSkipDomainCheck = true;
    }
    if (!bSkipDomainCheck) {
        if (pkImprovementDefinition->GetDomainHash() == Utilities::MakeHash("DOMAIN_LAND")) {
            if (pkPlot->IsWater()) return false;
        } else if (pkImprovementDefinition->GetDomainHash() == Utilities::MakeHash("DOMAIN_SEA")) {
            if (!pkPlot->IsWater()) return false;
        }
    }
    if (pkImprovementDefinition->IsAdjacentToLand() && !pkPlot->IsAdjacentToLand()) return false;

    if (pkImprovementDefinition->IsOnePerCity()) {
        const auto* player = GameCore::Player::Manager::Get().GetValidPlayer(ePlayer);
        if (player) {
            const auto owningCity = cityAttributes.GetOwningCity();
            if (owningCity.IsValid() && owningCity.GetPlayer() == ePlayer) {
                const auto* city = player->GetCities().Find(owningCity.GetID());
                if (city) {
                    const auto* map = Context::Globals::GetMap();
                    for (const auto& plotIndex : player->GetImprovements().GetImprovementPlots()) {
                        const auto* existingPlot = map->GetPlot(plotIndex);
                        if (!existingPlot || existingPlot->GetImprovementType() != eImprovement) continue;
                        if (owningCity == City::CManager::GetAttributes(existingPlot).GetOwningCity()) return false;
                    }
                }
            }
        }
    }

    const auto& adjacentTerrains = pkImprovementDefinition->GetValidAdjacentTerrains();
    if (adjacentTerrains.GetCount() != 0 && !ValidAdjacentTerrain(pkPlot, eImprovement)) return false;
    const auto& invalidAdjacentFeatures = pkImprovementDefinition->GetInvalidAdjacentFeature();
    if (invalidAdjacentFeatures.GetCount() != 0 && InvalidAdjacentFeature(pkPlot, eImprovement)) return false;

    const auto featureType = pkPlot->GetFeatureType();
    const auto visibleResource = GameCore::Map::Resource::Manager::GetVisibleResource(ePlayer,
                                                                                       pkPlot->GetResourceType());
    const auto& validResources = pkImprovementDefinition->GetValidResources();
    const auto* resource = visibleResource == static_cast<GameCore::ResourceTypes>(-1) ? nullptr :
        Definitions::GetResourceDefinitions().Find(static_cast<unsigned int>(visibleResource));
    if (resource) {
        const auto* modeDefinition = Definitions::GetImprovement_MODEDefinitions().Find(
            improvementDef->GetTypeHash());
        if (modeDefinition && (modeDefinition->IsIndustry() || modeDefinition->IsCorporation())) {
            if (!GameCore::Game::Economic::Manager::Edit().IsAllowedToUse(ePlayer)) return false;
            if (modeDefinition->IsIndustry()) {
                if (!GameCore::Game::Economic::Manager::Edit().CanCreateIndustryAt(
                        ePlayer, eImprovement, pkPlot, nullptr)) return false;
            } else if (modeDefinition->IsCorporation() &&
                       !GameCore::Game::Economic::Manager::Edit().CanFoundCorporationAt(
                           ePlayer, eImprovement, pkPlot, nullptr)) return false;
        }
        for (const auto& row : validResources) {
            if (!row) continue;
            const auto* validResource = row->GetResourceReference();
            if (!validResource || validResource->GetResourceTypeHash() != resource->GetResourceTypeHash()) continue;
            if (pkImprovementDefinition->IsEnforceTerrain()) {
                const auto eTerrainType = pkPlot->GetTerrainType();
                const auto* terrain = Definitions::GetTerrainDefinitions().Find(static_cast<unsigned int>(eTerrainType));
                if (terrain && !pkImprovementDefinition->GetValidTerrains().Contains(terrain)) return false;
            }
            if (featureType == static_cast<GameCore::FeatureTypes>(-1)) return true;
            if (!row->IsMustRemoveFeature()) return true;
            if (ValidFeature(ePlayer, eImprovement, featureType)) return true;
            if (pkImprovementDefinition->IsBuildable() &&
                !(ignoreOwnerAndRemovableFeatures && Definitions::GetFeatureDefinitions().Find(
                    static_cast<unsigned int>(pkPlot->GetFeatureType()))->IsRemovable())) return false;
        }
        if (!ignoreOwnerAndRemovableFeatures || resource->GetHarvests().GetCount() == 0) return false;
    }

    if (featureType != static_cast<GameCore::FeatureTypes>(-1)) {
        const auto* feature = Definitions::GetFeatureDefinitions().Find(static_cast<unsigned int>(featureType));
        if (feature) {
            if (ValidFeature(ePlayer, eImprovement, featureType)) return true;
            if (!pkImprovementDefinition->IsBuildable()) return false;
        }
        if (pkImprovementDefinition->IsBuildable() &&
            !(ignoreOwnerAndRemovableFeatures && Definitions::GetFeatureDefinitions().At(
                static_cast<unsigned int>(pkPlot->GetFeatureType()))->IsRemovable())) return false;
    }
    if (validResources.GetCount() > 0 && pkImprovementDefinition->IsEnforceTerrain()) return false;

    const auto terrainType = pkPlot->GetTerrainType();
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1) && static_cast<int>(ePlayer) <= 63) {
        auto& kPlayer = Context::Globals::GetPlayer(ePlayer);
        const auto* playerCity = Context::Globals::GetPlayer(ePlayer).GetCities().Find(cityAttributes.GetOwningCity().GetID());
        if (playerCity && playerCity->HasCityValidTerrainImprovement(eImprovement, terrainType)) return true;
    }

    const auto& validTerrains = Definitions::GetImprovement_ValidTerrainDefinitions();
    for (const auto& row : validTerrains) {
        bool bCivicValid = false;
        bool bTechValid = false;
        const auto* validTerrain = Definitions::GetImprovement_ValidTerrainDefinitions().At(
            static_cast<unsigned int>(row->GetCollectionIndex()));

        const auto& terrainDefinitions = Definitions::GetTerrainDefinitions();
        uint terrainHash = Utilities::MakeHash(validTerrain->GetTerrainType());
        const auto terrainDefinition = std::find_if(terrainDefinitions.begin(), terrainDefinitions.end(),
            // Linux XP2 RVA 0x2a3d690
            [&terrainHash](const GameCore::Definition::Terrain* const& candidate) {
                return candidate->GetTypeHash() == terrainHash;
            });
        if (terrainDefinition != terrainDefinitions.end() &&
            terrainType == static_cast<GameCore::TerrainTypes>((*terrainDefinition)->GetCollectionIndex())) {

            const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
            uint improvementHash = Utilities::MakeHash(validTerrain->GetImprovementType());
            const auto improvementDefinition = std::find_if(improvementDefinitions.begin(), improvementDefinitions.end(),
                // Linux XP2 RVA 0x2a3d6b0
                [&improvementHash](const GameCore::Definition::Improvement* const& candidate) {
                    return candidate->GetTypeHash() == improvementHash;
                });
            if (improvementDefinition != improvementDefinitions.end() &&
                (*improvementDefinition)->GetCollectionIndex() == static_cast<unsigned int>(eImprovement)) {

                if (!validTerrain->GetPrereqCivicReference()) bCivicValid = true;
                if (!validTerrain->GetPrereqTechReference()) bTechValid = true;
                if (bCivicValid && bTechValid) {
                    const auto& adjacentResources = pkImprovementDefinition->GetValidAdjacentResources();
                    if (adjacentResources.GetCount() > 0 || pkImprovementDefinition->IsAdjacentSeaResource() ||
                        pkImprovementDefinition->IsRequiresAdjacentBonusOrLuxury() ||
                        pkImprovementDefinition->IsRequiresAdjacentLuxury()) {
                        bool bValid = ValidAdjacentResource(pkPlot, eImprovement, ePlayer);
                        if (bValid) return true;
                    } else {
                        return true;
                    }
                }

                if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
                    const auto& player = Context::Globals::GetPlayer(ePlayer);
                    const auto& civicDefinitions = Definitions::GetCivicDefinitions();
                    if (validTerrain->GetPrereqCivic()) {
                        uint civicHash = Utilities::MakeHash(validTerrain->GetPrereqCivic());
                        const auto civicDefinition = std::find_if(civicDefinitions.begin(), civicDefinitions.end(),
                            // Linux XP2 RVA 0x2a3d6d0
                            [&civicHash](const GameCore::Definition::Civic* const& candidate) {
                                return candidate->GetTypeHash() == civicHash;
                            });
                        if (civicDefinition != civicDefinitions.end() && validTerrain->GetPrereqCivicReference() &&
                            player.GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(static_cast<int>((*civicDefinition)->GetCollectionIndex())))) {
                            bCivicValid = true;
                        } else {
                            return false;
                        }
                    }
                    if (bCivicValid && bTechValid) {
                        const auto& adjacentResources = pkImprovementDefinition->GetValidAdjacentResources();
                        if (adjacentResources.GetCount() > 0 || pkImprovementDefinition->IsAdjacentSeaResource() ||
                            pkImprovementDefinition->IsRequiresAdjacentBonusOrLuxury() ||
                            pkImprovementDefinition->IsRequiresAdjacentLuxury()) {
                            bool bValid = ValidAdjacentResource(pkPlot, eImprovement, ePlayer);
                            if (bValid) return true;
                        } else {
                            return true;
                        }
                    }

                    const auto& technologyDefinitions = Definitions::GetTechnologyDefinitions();
                    if (validTerrain->GetPrereqTech()) {
                        uint techHash = Utilities::MakeHash(validTerrain->GetPrereqTech());
                        const auto technologyDefinition = std::find_if(technologyDefinitions.begin(), technologyDefinitions.end(),
                            // Linux XP2 RVA 0x2a3d6f0
                            [&techHash](const GameCore::Definition::Technology* const& candidate) {
                                return candidate->GetTypeHash() == techHash;
                            });
                        if (technologyDefinition != technologyDefinitions.end() && validTerrain->GetPrereqTechReference() &&
                            player.GetTechs().HasTech(static_cast<GameCore::TechTypes>(static_cast<int>((*technologyDefinition)->GetCollectionIndex())))) {
                            bTechValid = true;
                        } else {
                            return false;
                        }
                    }
                    if (bCivicValid && bTechValid) {
                        const auto& adjacentResources = pkImprovementDefinition->GetValidAdjacentResources();
                        if (adjacentResources.GetCount() > 0 || pkImprovementDefinition->IsAdjacentSeaResource() ||
                            pkImprovementDefinition->IsRequiresAdjacentBonusOrLuxury() ||
                            pkImprovementDefinition->IsRequiresAdjacentLuxury()) {
                            bool bValid = ValidAdjacentResource(pkPlot, eImprovement, ePlayer);
                            if (bValid) return true;
                        } else {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a397f0
bool Builder::CanEverHave(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer) {
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1)) return false;
    auto* pkPlayer = &Context::Globals::GetPlayer(ePlayer);
    const auto* improvement = Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(eImprovement));
    if (!improvement) return false;
    const auto& traitRef = improvement->GetTraitReference();
    if (traitRef) {
        auto* context = Context::Globals::GetContext();
        const auto& configuration = context->GetConfiguration();
        const auto civilizationType = configuration.GetPlayerConfiguration(static_cast<unsigned int>(pkPlayer->GetID()))
                                          .GetCivilizationTypeID();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(
            static_cast<unsigned int>(civilizationType));
        const auto leaderType = configuration.GetPlayerConfiguration(static_cast<unsigned int>(pkPlayer->GetID()))
                                    .GetLeaderTypeID();
        const GameCore::Definition::LeaderReference leader =
            Definitions::GetLeaderDefinitions().Find(static_cast<unsigned int>(leaderType));
        if (!civilization) return false;
        if (!leader) return false;
        if (!civilization->GetTraitCollection().Contains(traitRef) &&
            !leader->GetTraitCollection().Contains(traitRef)) return false;
    }
    return true;

}

// Linux XP2 RVA 0x2a3d0b0
GameCore::ImprovementTypes Builder::GetBarbarianCampImprovement() const {
    GameCore::ImprovementTypes result = static_cast<GameCore::ImprovementTypes>(-1);
    const int count = Definitions::GetImprovementDefinitions().GetCount();
    for (int i = 0; i < count; ++i) {
        if (Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(i))->IsBarbarianCamp()) {
            result = static_cast<GameCore::ImprovementTypes>(i);
            break;
        }
    }
    return result;
}

// Linux XP2 RVA 0x2a39380
bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance* pkPlot) {
    const auto improvement = pkPlot->GetImprovementType();
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1)) return true;
    auto* map = Context::Globals::EditMap();
    auto& visibility = map->GetPlayerVisibility();
    if (!visibility.AreVisibilityUpdateMessagesDisabled()) {
        Reporting::Event::Send(0xe5b20b82, pkPlot->GetLocation(),
                              static_cast<int>(pkPlot->GetImprovementOwner()));
    }
    for (const auto player : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        auto& playerVisibility = Context::Globals::GetPlayerVisibility(player);
        if (playerVisibility.IsRevealed(pkPlot->GetLocation()))
            visibility.SetRevealedImprovementType(player, pkPlot->GetIndex(), improvement);
    }
    visibility.SetRevealedImprovementType(static_cast<GameCore::PlayerTypes>(1000), pkPlot->GetIndex(), improvement);
    if (!visibility.AreVisibilityUpdateMessagesDisabled()) {
        const auto observer = Context::Globals::GetLocalObserver();
        if (visibility.GetRevealedImprovementType(observer, pkPlot->GetIndex()) == improvement) {
            Reporting::Event::Send(0xf391d7b3, pkPlot->GetLocation(),
                static_cast<int>(visibility.GetVisibility(Context::Globals::GetLocalObserver())
                    .GetRevealedState(pkPlot->GetIndex())));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a3d100
bool Builder::RestoreVisualState() {
    auto* map = Context::Globals::GetMap();
    for (int i = 0; i < map->GetPlotCount(); ++i)
        RestoreVisualState(map->GetPlotUnchecked(i));
    return true;
}

// Linux XP2 RVA 0x2a3d150
bool Builder::RestoreVisibility(const GameCore::Map::Plot::Instance* pkPlot) {
    const auto improvement = pkPlot->GetImprovementType();
    if (improvement == static_cast<GameCore::ImprovementTypes>(-1)) return true;
    auto& visibility = Context::Globals::EditMap()->GetPlayerVisibility();
    if (visibility.AreVisibilityUpdateMessagesDisabled()) return true;
    const auto observer = Context::Globals::GetLocalObserver();
    if (visibility.GetRevealedImprovementType(observer, pkPlot->GetIndex()) == improvement) {
        Reporting::Event::Send(0xf391d7b3, pkPlot->GetLocation(),
            static_cast<int>(visibility.GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(pkPlot->GetIndex())));
    }
    return true;
}

// Linux XP2 RVA 0x2a3d210
bool Builder::RestoreVisibility() {
    auto* map = Context::Globals::GetMap();
    for (int i = 0; i < map->GetPlotCount(); ++i)
        RestoreVisibility(map->GetPlotUnchecked(i));
    return true;
}

// Linux XP2 RVA 0x2a3d260
bool Builder::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer == static_cast<GameCore::PlayerTypes>(-1)) return RestoreVisibility();
    const auto& map = GameCore::Map::GetInstance();
    auto& visibility = map.GetPlayerVisibility();
    const auto observer = Context::Globals::GetLocalObserver();
    if (observer == ePrevPlayer) return true;
    const auto& current = Context::Globals::GetPlayerVisibility(observer);
    const auto& previous = Context::Globals::GetPlayerVisibility(ePrevPlayer);
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        const auto* plot = map.GetPlotUnchecked(i);
        const auto now = visibility.GetRevealedImprovementType(observer, i);
        const auto before = visibility.GetRevealedImprovementType(ePrevPlayer, i);
        if (now == static_cast<GameCore::ImprovementTypes>(-1) && before == static_cast<GameCore::ImprovementTypes>(-1)) continue;
        const auto state = current.GetRevealedState(static_cast<unsigned int>(i));
        if ((now != before || previous.GetRevealedState(static_cast<unsigned int>(i)) != state) && (now != static_cast<GameCore::ImprovementTypes>(-1) || before != static_cast<GameCore::ImprovementTypes>(-1)))
            Reporting::Event::Send(0xf391d7b3, plot->GetLocation(), static_cast<int>(state));
    }
    return true;
}

// Linux XP2 RVA 0x2a3a9d0
bool Builder::ValidAdjacentTerrain(const GameCore::Map::Plot::Instance* pkPlot,
                                   GameCore::ImprovementTypes eImprovement) const {
    const GameCore::Definition::ImprovementReference pkImprovementDefinition =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
    const auto& kValidAdjacentTerrains = pkImprovementDefinition->GetValidAdjacentTerrains();
    int iAdjacent = 0;
    if (kValidAdjacentTerrains.GetCount() > 0) {
        const auto* pMap = Context::Globals::GetMap();
        for (const auto& pValidTerrainReference : kValidAdjacentTerrains) {
            if (!pValidTerrainReference) continue;
            const auto* terrain = pValidTerrainReference->GetTerrainReference();
            const auto eValidTerrainType = static_cast<GameCore::TerrainTypes>(terrain->GetCollectionIndex());
            for (int iI = 0; iI < 6; ++iI) {
                if (pMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI)) && pMap->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI))->GetTerrainType() == eValidTerrainType) ++iAdjacent;
            }
        }
        if (iAdjacent >= pkImprovementDefinition->GetValidAdjacentTerrainAmount()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a3aae0
bool Builder::InvalidAdjacentFeature(const GameCore::Map::Plot::Instance* pkPlot,
                                     GameCore::ImprovementTypes eImprovement) const {
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
    const auto& invalidAdjacentFeatures = improvement->GetInvalidAdjacentFeature();
    if (invalidAdjacentFeatures.GetCount() != 0) {
        const auto* map = Context::Globals::GetMap();
        for (const auto* row : invalidAdjacentFeatures) {
            if (!row) continue;
            const auto* feature = row->GetFeatureReference();
            const auto invalidFeatureType = static_cast<GameCore::FeatureTypes>(feature->GetCollectionIndex());
            for (int i = 0; i < 6; ++i) {
                if (map->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(),
                                                            static_cast<GameCore::DirectionTypes>(i)) && map->GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(),
                                                            static_cast<GameCore::DirectionTypes>(i))->GetFeatureType() == invalidFeatureType) return true;
            }
        }
        return false;
    }
    return false;
}

// Linux XP2 RVA 0x2a3afe0
bool Builder::ValidAdjacentResource(const GameCore::Map::Plot::Instance* pkPlot,
                                    GameCore::ImprovementTypes eImprovement,
                                    GameCore::PlayerTypes ePlayer) const {
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(eImprovement));
    const auto& validAdjacentResources = improvement->GetValidAdjacentResources();
    if (validAdjacentResources.GetCount() != 0) {
        bool hasValidAdjacentResource = false;
        const auto* map = Context::Globals::GetMap();
        for (const auto& row : validAdjacentResources) {
            if (!hasValidAdjacentResource) {
                if (row) {
                    const auto resource = static_cast<GameCore::ResourceTypes>(row->GetCollectionIndex());
                    // Linux XP2 RVA 0x2a3d940
                    auto checkNeighborFcn = [&hasValidAdjacentResource, resource](const GameCore::Map::Plot::Instance* adjacent) {
                        if (adjacent && !hasValidAdjacentResource) hasValidAdjacentResource |= adjacent->GetResourceType() == resource;
                    };
                    map->IterateNeighbors(pkPlot, 1, checkNeighborFcn);
                }
            }
        }
        if (!hasValidAdjacentResource) return false;
        return true;
    } else if (improvement->IsAdjacentSeaResource()) {
        bool hasAdjacentSeaResource = false;
        const auto* map = Context::Globals::GetMap();
        // Linux XP2 RVA 0x2a3da40
        auto checkNeighborFcn = [&hasAdjacentSeaResource, map, ePlayer](const GameCore::Map::Plot::Instance* adjacent) {
            if (!adjacent->IsWater()) return;
            const auto resource = map->GetPlayerVisibility().GetRevealedResourceType(
                ePlayer, adjacent->GetIndex());
            if (resource != static_cast<GameCore::ResourceTypes>(-1) &&
                Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource))->GetResourceClassTypeHash() !=
                    GameCore::Utilities::MakeHash("RESOURCECLASS_ARTIFACT"))
                hasAdjacentSeaResource = true;
        };
        map->IterateNeighbors(pkPlot, 1, checkNeighborFcn);
        return hasAdjacentSeaResource;
    } else if (improvement->IsRequiresAdjacentBonusOrLuxury()) {
        bool hasAdjacentBonusOrLuxury = false;
        const auto* map = Context::Globals::GetMap();
        // Linux XP2 RVA 0x2a3db90
        auto checkNeighborFcn = [&hasAdjacentBonusOrLuxury, map, ePlayer](const GameCore::Map::Plot::Instance* adjacent) {
            const auto resource = map->GetPlayerVisibility().GetRevealedResourceType(
                ePlayer, adjacent->GetIndex());
            if (resource == static_cast<GameCore::ResourceTypes>(-1)) return;
            const auto classType = Definitions::GetResourceDefinitions().At(
                static_cast<unsigned int>(resource))->GetResourceClassTypeHash();
            if (classType == 0xa9f06a65 || classType == 0xa3fcd07b) hasAdjacentBonusOrLuxury = true;
        };
        map->IterateNeighbors(pkPlot, 1, checkNeighborFcn);
        return hasAdjacentBonusOrLuxury;
    } else if (improvement->IsRequiresAdjacentLuxury()) {
        bool hasAdjacentLuxury = false;
        const auto* map = Context::Globals::GetMap();
        // Linux XP2 RVA 0x2a3dcd0
        auto checkNeighborFcn = [&hasAdjacentLuxury, map, ePlayer](const GameCore::Map::Plot::Instance* adjacent) {
            const auto resource = map->GetPlayerVisibility().GetRevealedResourceType(
                ePlayer, adjacent->GetIndex());
            if (resource != static_cast<GameCore::ResourceTypes>(-1) &&
                Definitions::GetResourceDefinitions().Find(static_cast<unsigned int>(resource))->GetResourceClassTypeHash() == 0xa9f06a65)
                hasAdjacentLuxury = true;
        };
        map->IterateNeighbors(pkPlot, 1, checkNeighborFcn);
        return hasAdjacentLuxury;
    }
    return false;
}

// Linux XP2 RVA 0x2a3abc0
bool Builder::ValidFeature(GameCore::PlayerTypes ePlayer, GameCore::ImprovementTypes eImprovement,
                           GameCore::FeatureTypes eFeature) const {
    const auto* feature = Definitions::GetFeatureDefinitions().Find(static_cast<unsigned int>(eFeature));
    if (!feature) return false;
    const auto* improvement = Definitions::GetImprovementDefinitions().Find(
        static_cast<unsigned int>(eImprovement));
    if (!improvement) return false;

    const auto& validFeatures = Definitions::GetImprovement_ValidFeatureDefinitions();
    for (const auto& row : validFeatures) {
        bool bCivicValid = false;
        bool bTechValid = false;
        const auto* validFeature = Definitions::GetImprovement_ValidFeatureDefinitions().At(
            static_cast<unsigned int>(row->GetCollectionIndex()));

        const auto& featureDefinitions = Definitions::GetFeatureDefinitions();
        uint featureHash = Utilities::MakeHash(validFeature->GetFeatureType());
        const auto featureDefinition = std::find_if(featureDefinitions.begin(), featureDefinitions.end(),
            [&featureHash](const GameCore::Definition::Feature* const& candidate) {
                return candidate->GetTypeHash() == featureHash;
            });
        if (featureDefinition != featureDefinitions.end() &&
            (*featureDefinition)->GetCollectionIndex() == static_cast<unsigned int>(eFeature)) {

            const auto& improvementDefinitions = Definitions::GetImprovementDefinitions();
            uint improvementHash = Utilities::MakeHash(validFeature->GetImprovementType());
            const auto improvementDefinition = std::find_if(improvementDefinitions.begin(), improvementDefinitions.end(),
                [&improvementHash](const GameCore::Definition::Improvement* const& candidate) {
                    return candidate->GetTypeHash() == improvementHash;
                });
            if (improvementDefinition != improvementDefinitions.end() &&
                (*improvementDefinition)->GetCollectionIndex() == static_cast<unsigned int>(eImprovement)) {

                if (!validFeature->GetPrereqCivicReference()) bCivicValid = true;
                if (!validFeature->GetPrereqTechReference()) bTechValid = true;
                if (bCivicValid && bTechValid) return true;

                if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
                    const auto& player = Context::Globals::GetPlayer(ePlayer);
                    const auto& civicDefinitions = Definitions::GetCivicDefinitions();
                    if (validFeature->GetPrereqCivic()) {
                        uint civicHash = Utilities::MakeHash(validFeature->GetPrereqCivic());
                        const auto civicDefinition = std::find_if(civicDefinitions.begin(), civicDefinitions.end(),
                            [&civicHash](const GameCore::Definition::Civic* const& candidate) {
                                return candidate->GetTypeHash() == civicHash;
                            });
                        if (civicDefinition != civicDefinitions.end() && validFeature->GetPrereqCivicReference() &&
                            player.GetCulture().HasCivic(static_cast<GameCore::CivicTypes>(static_cast<int>((*civicDefinition)->GetCollectionIndex())))) {
                            bCivicValid = true;
                        } else {
                            return false;
                        }
                    }
                    if (bCivicValid && bTechValid) return true;

                    const auto& technologyDefinitions = Definitions::GetTechnologyDefinitions();
                    if (validFeature->GetPrereqTech()) {
                        uint techHash = Utilities::MakeHash(validFeature->GetPrereqTech());
                        const auto technologyDefinition = std::find_if(technologyDefinitions.begin(), technologyDefinitions.end(),
                            [&techHash](const GameCore::Definition::Technology* const& candidate) {
                                return candidate->GetTypeHash() == techHash;
                            });
                        if (technologyDefinition != technologyDefinitions.end() && validFeature->GetPrereqTechReference() &&
                            player.GetTechs().HasTech(static_cast<GameCore::TechTypes>(static_cast<int>((*technologyDefinition)->GetCollectionIndex())))) {
                            bTechValid = true;
                        } else {
                            return false;
                        }
                    }
                    if (bCivicValid && bTechValid) return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2a3c4e0
bool Builder::CanHaveWonder(const GameCore::Map::Plot::Instance* pkPlot,
                            GameCore::BuildingTypes eWonder, GameCore::PlayerTypes ePlayer,
                            bool ignoreOwner, bool ignoreRemovableFeatures,
                            bool ignoreHarvestableResources, bool ignoreAdjacentDistrictRequirement,
                            bool modifiedValidFeature, const GameCore::City::Instance* pkCity) const {
    const auto* map = Context::Globals::GetMap();
    if (!map) return false;
    const auto* building = Definitions::GetBuildingDefinitions().At(static_cast<unsigned int>(eWonder));
    if (!building || pkPlot->IsCity()) return false;
    const auto& attributes = City::CManager::GetAttributes(pkPlot);
    if (attributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) return false;
    if (GameCore::Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
    if (!ignoreOwner && (ePlayer == static_cast<GameCore::PlayerTypes>(-1) || pkPlot->GetOwner() != ePlayer)) return false;
    const uint purchaseCityID = attributes.GetOwningCity().GetID();
    if (pkCity) {
        if (pkCity->GetID() != purchaseCityID && !(ignoreOwner && purchaseCityID == 0xffffffffu)) return false;
        if (map->GetPlotDistance(pkCity->GetLocation(), pkPlot->GetLocation()) > 3) return false;
    }
    const auto resourceType = GameCore::Map::Resource::Manager::GetVisibleResource(ePlayer, pkPlot->GetResourceType());
    if (resourceType != static_cast<GameCore::ResourceTypes>(-1)) {
        if (!ignoreHarvestableResources) return false;
        const auto* resource = Definitions::GetResourceDefinitions().At(
            static_cast<unsigned int>(pkPlot->GetResourceType()));
        if (!resource->GetHarvests().GetCount()) return false;
    }
    if (attributes.GetWonderType() != static_cast<GameCore::BuildingTypes>(-1) && attributes.IsWonderComplete()) return false;
    if (building->IsRequiresRiver() && !pkPlot->IsRiver()) return false;
    if (building->IsCoast() && !pkPlot->IsCoastalLand(-1)) return false;
    if (building->IsMustBeLake() && !pkPlot->IsLake()) return false;
    if (building->IsMustBeAdjacentLand() && !pkPlot->IsAdjacentToLand()) return false;
    if (building->IsMustNotBeLake() && pkPlot->IsLake()) return false;
    const auto improvementType = pkPlot->GetImprovementType();
    if (improvementType != static_cast<GameCore::ImprovementTypes>(-1)) {
        const auto* improvement = Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(pkPlot->GetImprovementType()));
        if (!improvement->IsRemovable()) return false;
    }
    if (building->IsAdjacentToMountain()) {
        bool found = false;
        for (int d = 0; d < 6; ++d) {
            const auto* adjacent = map->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d));
            if (adjacent && adjacent->IsMountain()) found = true;
        }
        if (!found) return false;
    }
    if (building->IsAdjacentCapital()) {
        bool found = false;
        for (int d = 0; d < 6; ++d) {
            const auto* adjacent = map->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d));
            if (!adjacent || !adjacent->IsCity()) continue;
            const auto* city = City::CManager::GetCity(adjacent->GetCityAttributes().GetOwningCity());
            if (city->IsCapital() && city->GetOwner() == pkPlot->GetOwner()) found = true;
        }
        if (!found) return false;
    }
    const auto& adjacentImprovement = building->GetAdjacentImprovementReference();
    if (adjacentImprovement) {
        bool found = false;
        const auto* pMap = Context::Globals::GetMap();
        const auto type = static_cast<GameCore::ImprovementTypes>(static_cast<int>(adjacentImprovement->GetCollectionIndex()));
        const auto adjacentImprovementPlot = [&found, type](const GameCore::Map::Plot::Instance* adjacent) {
            if (!adjacent || found) return;
            if (adjacent->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) return;
            if (adjacent->GetImprovementType() != type) return;
            GameCore::Player::Manager& playerManager = GameCore::Player::Manager::GetInstance();
            GameCore::Player::Instance& player = playerManager.GetPlayer(adjacent->GetOwner());
            if (adjacent->IsImprovementPillaged()) return;
            if (player.GetImprovements().IsOccupiedByEnemy(adjacent->GetIndex())) return;
            found = true;
        };
        pMap->IterateRing(pkPlot, 1, adjacentImprovementPlot);
        if (!found) return false;
    }

    bool bMissingRequiredFeature = false;
    bool bHasInvalidFeature = false;
    bool bSkipTerrainCheck = false;
    bool bIsWonderValidPlacement = false;

    const auto& requiredFeatures = building->GetRequiredFeatures();
    const auto& validFeatures = building->GetValidFeatures();
    const auto eFeatureType = pkPlot->GetFeatureType();
    if (eFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
        const auto& pkFeatures = Definitions::GetFeatureDefinitions();
        const auto& pkFeaturesXP2 = Definitions::GetFeature_XP2Definitions();
        const auto* pFeature = pkFeatures.Find(static_cast<unsigned int>(eFeatureType));
        if (pFeature) {
            const auto* pXP2FeatureInfo = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
            if (pXP2FeatureInfo && pXP2FeatureInfo->IsValidWonderPlacement()) bIsWonderValidPlacement = true;
        }
    }

    if (requiredFeatures.GetCount() > 0) {
        bMissingRequiredFeature = true;
        if (eFeatureType == static_cast<GameCore::FeatureTypes>(-1)) {
            return false;
        } else {
            const auto* featureInfo = Definitions::GetFeatureDefinitions().Find(static_cast<unsigned int>(eFeatureType));
            if (requiredFeatures.Contains(featureInfo)) {
                bMissingRequiredFeature = false;
                bSkipTerrainCheck = true;
            }
        }
    } else if (!modifiedValidFeature && eFeatureType != static_cast<GameCore::FeatureTypes>(-1) &&
               !(ignoreRemovableFeatures && Definitions::GetFeatureDefinitions().Find(
                   static_cast<unsigned int>(pkPlot->GetFeatureType()))->IsRemovable()) && !bIsWonderValidPlacement) {
        const auto* featureInfo = Definitions::GetFeatureDefinitions().Find(static_cast<unsigned int>(eFeatureType));
        bHasInvalidFeature = true;
        if (validFeatures.GetCount() > 0 && validFeatures.Contains(featureInfo)) {
            bHasInvalidFeature = false;
            bSkipTerrainCheck = true;
        }
    }
    if (bHasInvalidFeature || bMissingRequiredFeature) {
        if (bMissingRequiredFeature || !ignoreRemovableFeatures || !Definitions::GetFeatureDefinitions().Find(
                static_cast<unsigned int>(pkPlot->GetFeatureType()))->IsRemovable()) return false;
    }
    if (GameCore::Game::Fallout::Manager::GetInstance().GetFalloutPreventsWork(pkPlot->GetIndex())) return false;
    if (GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex())) return false;
    if (!bSkipTerrainCheck) {
        const auto eTerrainType = pkPlot->GetTerrainType();
        const auto* terrainInfo = Definitions::GetTerrainDefinitions().At(static_cast<unsigned int>(eTerrainType));
        const auto& validTerrains = building->GetValidTerrains();
        bool bTerrainValid = false;
        bool bOneMoreTerrainEntries = validTerrains.GetCount() > 0;
        if (validTerrains.GetCount() == 0 || validTerrains.Contains(terrainInfo)) bTerrainValid = true;
        if (bOneMoreTerrainEntries && !bTerrainValid) return false;
        if (!bOneMoreTerrainEntries && pkPlot->IsWater()) return false;
        if ((pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsCanyon()) && validTerrains.GetCount() == 0)
            return false;
    }

    const auto* buildingXP2 = Definitions::GetBuilding_XP2Definitions().Find(building->GetBuildingTypeHash());
    if (buildingXP2 && buildingXP2->IsBridge()) {
        if (!pkPlot->IsWater()) return false;
        bool previousShallowWater = false;
        int shallowWaterTransitions = 0;
        for (int d = 0; d < 6; ++d) {
            const auto* adjacent = map->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d));
            if (!adjacent) continue;
            const bool shallowWater = adjacent->IsShallowWater();
            if (d != 0 && previousShallowWater != shallowWater) ++shallowWaterTransitions;
            previousShallowWater = shallowWater;
        }
        if (shallowWaterTransitions != 3 && shallowWaterTransitions != 4) return false;
        bool hasLandAcrossWater = false;
        for (int d = 0; d < 3 && !hasLandAcrossWater; ++d) {
            const auto* first = map->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d));
            const auto* opposite = map->GetAdjacentPlot(
                pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d + 3));
            if (first && opposite && !first->IsWater() && !opposite->IsWater() &&
                !first->IsImpassable() && !opposite->IsImpassable()) {
                hasLandAcrossWater = true;
            }
        }
        if (!hasLandAcrossWater) return false;
    } else if (buildingXP2 && buildingXP2->IsCanalWonder()) {
        if (GameCore::Rules::Cities::Get().CanHaveCanal(pkPlot, nullptr, false)) return false;
        if (GameCore::Rules::Cities::Get().GetCanalWonderDirection(pkPlot) == static_cast<GameCore::DirectionTypes>(-1))
            return false;
    }

    bool bAdjacentDistrict = false;
    bool bAdjacentResource = false;
    bool bAdjacencyNotRequiredResource = true;
    bool bAdjacencyNotRequiredDistrict = true;
    const auto* pAdjacentDistrict = building->GetAdjacentDistrictReference();
    const auto* pAdjacentResource = building->GetAdjacentResourceReference();
    if (pAdjacentDistrict && !ignoreAdjacentDistrictRequirement) {
        const auto eDistrict = static_cast<GameCore::DistrictTypes>(pAdjacentDistrict->GetCollectionIndex());
        bAdjacencyNotRequiredDistrict = false;
        const auto* pkMap = Context::Globals::GetMap();
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjacentPlot && pkAdjacentPlot->GetOwner() == ePlayer &&
                pkAdjacentPlot->GetCityAttributes().GetOwningCity() == pkPlot->GetCityAttributes().GetOwningCity()) {
                if (pkAdjacentPlot->GetCityAttributes().GetDistrictType() == eDistrict &&
                    pkAdjacentPlot->GetCityAttributes().IsDistrictComplete()) bAdjacentDistrict = true;

                const auto* pDistrictInfo = Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(eDistrict));
                const auto& replacesDistrict = pDistrictInfo->GetReplacedByCollection();
                for (const auto& pReplaceReference : replacesDistrict) {
                    if (!pReplaceReference) continue;
                    const auto* replacement = pReplaceReference->GetReplacementDistrictReference();
                    if (!replacement) continue;
                    const auto eDistrictReplacement = static_cast<GameCore::DistrictTypes>(replacement->GetCollectionIndex());
                    if (pkAdjacentPlot->GetCityAttributes().GetDistrictType() == eDistrictReplacement &&
                        pkAdjacentPlot->GetCityAttributes().IsDistrictComplete()) bAdjacentDistrict = true;
                }
            }
        }
    }
    if (pAdjacentResource) {
        const auto eResource = static_cast<GameCore::ResourceTypes>(pAdjacentResource->GetCollectionIndex());
        bAdjacencyNotRequiredResource = false;
        const auto* pkMap = Context::Globals::GetMap();
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjacentPlot && pkAdjacentPlot->GetResourceType() == eResource) bAdjacentResource = true;
        }
    }
    if ((bAdjacencyNotRequiredDistrict || bAdjacentDistrict) &&
        (bAdjacencyNotRequiredResource || bAdjacentResource)) return true;
    return false;
}

// Linux XP2 RVA 0x2a3b570
bool Builder::SetDistrictType(int iX, int iY, GameCore::DistrictTypes eNewValue,
                              GameCore::PlayerTypes eBuilder) {
    return SetDistrictType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eBuilder);
}

// Linux XP2 RVA 0x2a3b5b0
bool Builder::SetDistrictType(GameCore::Map::Plot::Instance* pkPlot, GameCore::DistrictTypes eNewValue,
                              GameCore::PlayerTypes eBuilder) {
    auto& kPlotCityAttributes = City::CManager::EditAttributes(pkPlot);
    const auto eOldDistrict = kPlotCityAttributes.GetDistrictType();
    const auto eOldImprovement = pkPlot->GetImprovementType();
    if (eOldDistrict != eNewValue) {
        auto kPlotCityID = kPlotCityAttributes.GetOwningCity();
        if (kPlotCityID.GetOwner() == eBuilder) {
            auto* city = Context::Globals::GetPlayer(eBuilder).GetCities().Find(kPlotCityID.GetID());
            if (!city) return false;
            DestroyDistrict(pkPlot->GetLocation());
            city->EditDistricts().Create(pkPlot->GetLocation(), eNewValue, false, false);
            pkPlot->GetArea();
            const auto owner = pkPlot->GetOwner();
            if (eOldImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
                SetImprovementPillaged(pkPlot, false, static_cast<GameCore::PlayerTypes>(-1));
                SetImprovementType(pkPlot, static_cast<GameCore::ImprovementTypes>(-1),
                                   eBuilder, static_cast<GameCore::DirectionTypes>(-1), false);
            }
            Context::Globals::EditPlayer(owner).EditDistricts().AwardDistrictCreateYield(
                eNewValue, eOldImprovement, pkPlot);
        } else {
            if (eNewValue != static_cast<GameCore::DistrictTypes>(-1)) return false;
            DestroyDistrict(pkPlot->GetLocation());
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a3b780
bool Builder::CanHaveDistrict(const GameCore::Map::Plot::Instance* pkPlot,
                              GameCore::DistrictTypes eDistrict, GameCore::PlayerTypes ePlayer,
                              bool ignoreOwner, bool ignoreRemovableFeatures,
                              bool ignoreHarvestableResources, bool modifiedValidFeature,
                              const GameCore::City::Instance* pkCity) const {
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;
    const GameCore::Definition::DistrictReference pkDistictDefinition =
        Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(eDistrict));
    if (!pkDistictDefinition) return false;
    if (pkPlot->IsCity()) return false;
    if (GameCore::Game::NationalParks::Get().IsNationalPark(pkPlot->GetLocation())) return false;
    if (GameCore::Map::Terrain::Manager::Get().IsFlooded(pkPlot->GetIndex())) return false;

    const GameCore::Map::Plot::CityAttributes& kCityAttributes = City::CManager::GetAttributes(pkPlot);
    bool isContinuingDistrict = kCityAttributes.GetDistrictType() == eDistrict && !kCityAttributes.IsDistrictComplete();
    if (!isContinuingDistrict) {
        if (kCityAttributes.GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1)) {
            if (pkCity && kCityAttributes.GetOwningCity() == pkCity->GetComponentID()) {
                const auto* pkExistingDistrict = pkCity->GetDistricts().Find(kCityAttributes.GetDistrict().GetID());
                if (pkExistingDistrict && pkExistingDistrict->IsPillaged() && eDistrict == pkExistingDistrict->GetType())
                    return true;
            }
            return false;
        } else if (pkDistictDefinition->GetMaxPerPlayer() >= 0.0f &&
                   Context::Globals::GetPlayer(ePlayer).GetDistricts().GetNumDistrictsOfType(eDistrict, true, true)) {
            return false;
        }
    }
    if (!ignoreOwner && (ePlayer == static_cast<GameCore::PlayerTypes>(-1) || pkPlot->GetOwner() != ePlayer)) return false;

    const uint purchaseCityID = kCityAttributes.GetOwningCity().GetID();
    if (pkCity) {
        if (pkCity->GetID() != purchaseCityID && !(ignoreOwner && purchaseCityID == 0xffffffffu)) return false;
        int iDistanceFromCity = pkMap->GetPlotDistance(pkCity->GetLocation(), pkPlot->GetLocation());
        if (static_cast<uint>(iDistanceFromCity) > 3u) return false;
    }

    const auto& requiredFeatures = pkDistictDefinition->GetRequiredFeatures();
    GameCore::FeatureTypes eFeatureType = pkPlot->GetFeatureType();
    bool bIsDistrictValidPlacement = false;
    bool bIgnoreFeatures = false;
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1) && !pkDistictDefinition->IsCoast()) {
        const auto& kPlayer = Context::Globals::GetPlayer(ePlayer);
        if (kPlayer.GetDistricts().HasAnyRequiredFeatures() && GameCore::Rules::Economic::Get().IsSpecialtyDistrict(eDistrict)) {
            if (!kPlayer.GetDistricts().HasThisRequiredFeatureForSpecialtyDistrict(eFeatureType, eDistrict))
                return false;
            bIgnoreFeatures = true;
        }
    }
    if (!bIgnoreFeatures) {
        if (eFeatureType != static_cast<GameCore::FeatureTypes>(-1)) {
            const auto& pkFeatures = Definitions::GetFeatureDefinitions();
            const auto& pkFeaturesXP2 = Definitions::GetFeature_XP2Definitions();
            const auto* pFeature = pkFeatures.Find(static_cast<unsigned int>(eFeatureType));
            if (pFeature) {
                const auto* pXP2FeatureInfo = pkFeaturesXP2.Find(pFeature->GetFeatureTypeHash());
                if (pXP2FeatureInfo && pXP2FeatureInfo->IsValidDistrictPlacement())
                    bIsDistrictValidPlacement = true;
            }
        }
        if (requiredFeatures.GetCount() > 0) {
            if (eFeatureType == static_cast<GameCore::FeatureTypes>(-1)) {
                return false;
            } else {
                const auto* const featureInfo = Definitions::GetFeatureDefinitions().At(static_cast<unsigned int>(eFeatureType));
                if (!requiredFeatures.Contains(featureInfo)) return false;
            }
        } else if (!modifiedValidFeature && pkPlot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1) &&
                   !(ignoreRemovableFeatures && Definitions::GetFeatureDefinitions().Find(
                       static_cast<unsigned int>(pkPlot->GetFeatureType()))->IsRemovable()) && !bIsDistrictValidPlacement) {
            return false;
        }
    }
    if (!isContinuingDistrict) {
        if (GameCore::Map::Resource::Manager::GetVisibleResource(ePlayer, pkPlot->GetResourceType()) != static_cast<GameCore::ResourceTypes>(-1)) {
            if (!ignoreHarvestableResources || Definitions::GetResourceDefinitions().At(
                    static_cast<unsigned int>(pkPlot->GetResourceType()))->GetHarvests().GetCount() == 0)
                return false;
        }
    }
    if (kCityAttributes.GetWonderType() != static_cast<GameCore::BuildingTypes>(-1) && kCityAttributes.IsWonderComplete()) return false;
    if (pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsCanyon()) return false;
    if (pkDistictDefinition->IsCoast() && !pkPlot->IsShallowWater()) return false;
    if (!pkDistictDefinition->IsCoast() && pkPlot->IsWater()) return false;
    if (pkDistictDefinition->IsAdjacentToLand() && !pkPlot->IsAdjacentToLand()) return false;
    const auto improvementType = pkPlot->GetImprovementType();
    if (improvementType != static_cast<GameCore::ImprovementTypes>(-1)) {
        const auto* improvement = Definitions::GetImprovementDefinitions().Find(
            static_cast<unsigned int>(pkPlot->GetImprovementType()));
        if (!improvement->IsRemovable()) return false;
    }
    if (GameCore::Game::Fallout::Manager::GetInstance().GetFalloutPreventsWork(pkPlot->GetIndex())) return false;
    if (pkCity) {
        if (pkDistictDefinition->IsOnePerCity()) {
            if (!ignoreOwner || purchaseCityID != 0xffffffffu) {
                if (pkCity->GetDistricts().GetNumDistrictsOfType(eDistrict, false, true) > 0 && !isContinuingDistrict)
                    return false;
            }
        }
        for (const auto& sharedIt : pkDistictDefinition->GetMutuallyExclusiveDistrictReference()) {
            if (sharedIt) {
                auto eExclusiveDistrict = static_cast<GameCore::DistrictTypes>(
                    sharedIt->GetMutuallyExclusiveDistrictReference()->GetCollectionIndex());
                if (pkCity->GetDistricts().HasDistrict(
                        Context::Globals::GetPlayer(ePlayer).GetDistricts().GetBuildDistrict(eExclusiveDistrict), false, false))
                    return false;
            }
        }
    }
    if (GameCore::Rules::Districts::Get().CanBeBuiltAdjacentToCity(eDistrict, ePlayer)) {
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjacentPlot && pkAdjacentPlot->IsCity()) return false;
        }
    }

    const auto eTerrainType = pkPlot->GetTerrainType();
    const auto* terrainInfo = Definitions::GetTerrainDefinitions().At(static_cast<unsigned int>(eTerrainType));
    const auto& validTerrains = pkDistictDefinition->GetValidTerrains();
    bool bTerrainValid = false;
    bool bOneMoreTerrainEntries = validTerrains.GetCount() > 0;
    if (validTerrains.GetCount() == 0 || validTerrains.Contains(terrainInfo)) bTerrainValid = true;
    if (bOneMoreTerrainEntries && !bTerrainValid) return false;
    if ((pkPlot->IsImpassable() || pkPlot->IsMountain() || pkPlot->IsCanyon()) && validTerrains.GetCount() == 0)
        return false;

    if (pkDistictDefinition->IsAqueduct()) {
        GameCore::FeatureTypes eFeatureOasis = static_cast<GameCore::FeatureTypes>(-1);
        const auto* featureDef = Definitions::GetFeatureDefinitions().Find(0x621f53a3);
        if (featureDef) eFeatureOasis = static_cast<GameCore::FeatureTypes>(featureDef->GetCollectionIndex());

        const uint purchaseCityID = kCityAttributes.GetOwningCity().GetID();
        if (purchaseCityID == 0xffffffffu) return false;
        auto* pkPurchaseCity = Context::Globals::GetPlayer(ePlayer).GetCities().Find(purchaseCityID);
        if (!pkPurchaseCity) return false;
        const GameCore::Map::Plot::Instance* pkCityPlot = nullptr;
        for (int iI = 0; iI < 6; ++iI) {
            const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
            if (pkAdjacentPlot && pkAdjacentPlot->IsCity() && pkPurchaseCity->GetLocation() == pkAdjacentPlot->GetLocation()) {
                pkCityPlot = pkAdjacentPlot;
                break;
            }
        }
        if (pkCityPlot) {
            for (int iI = 0; iI < 6; ++iI) {
                const auto* pkAdjacentPlot = pkMap->GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(iI));
                if (pkAdjacentPlot && pkAdjacentPlot != pkCityPlot) {
                    if (pkAdjacentPlot->IsLake() || pkAdjacentPlot->IsMountain()) {
                        return true;
                    } else if (eFeatureOasis != static_cast<GameCore::FeatureTypes>(-1) && pkAdjacentPlot->GetFeatureType() == eFeatureOasis) {
                        return true;
                    } else if (pkPlot->IsRiverCrossing(static_cast<GameCore::DirectionTypes>(iI))) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

    const auto& districtsXP2 = Definitions::GetDistrict_XP2Definitions();
    const auto* pkXP2DistrictInfo = districtsXP2.Find(pkDistictDefinition->GetDistrictTypeHash());
    if (pkXP2DistrictInfo && pkXP2DistrictInfo->IsCanal()) {
        if (!GameCore::Rules::Cities::Get().CanHaveCanal(pkPlot, nullptr, true)) return false;
    }
    const auto* districtInfoXP2 = districtsXP2.Find(pkDistictDefinition->GetDistrictTypeHash());
    if (pkCity && districtInfoXP2 && districtInfoXP2->IsOnePerRiver()) {
        auto& kRiverManager = GameCore::Map::River::Manager::Edit();
        const auto eRiver = kRiverManager.GetRiverForFloodplain(pkPlot->GetIndex());
        if (eRiver == static_cast<GameCore::NamedRiverTypes>(-1)) {
            return false;
        } else if (kRiverManager.GetRiverEdgesAtPlot(pkPlot->GetIndex()) < 2) {
            return false;
        } else {
            GameCore::PlayerTypes eDistrictOwner = static_cast<GameCore::PlayerTypes>(-1);
            const bool bAnyPlayerHasCompletedOnRiver = kRiverManager.HasDistrictOnFloodplain(
                eDistrict, eRiver, true, static_cast<GameCore::PlayerTypes>(-1), eDistrictOwner);
            const bool bThisPlayerHasStartedOnRiver = kRiverManager.HasDistrictOnFloodplain(
                eDistrict, eRiver, false, pkCity->GetOwner(), eDistrictOwner);
            if (!bAnyPlayerHasCompletedOnRiver && (!bThisPlayerHasStartedOnRiver || pkPlot->GetDistrictType() == eDistrict))
                return true;
            return false;
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a3c1f0
bool Builder::SetWonderType(int iX, int iY, GameCore::BuildingTypes eNewValue,
                            GameCore::PlayerTypes eBuilder) {
    return SetWonderType(Context::Globals::EditMap()->EditPlot(iX, iY), eNewValue, eBuilder);
}

// Linux XP2 RVA 0x2a3c230
bool Builder::SetWonderType(GameCore::Map::Plot::Instance* pkPlot, GameCore::BuildingTypes eNewValue,
                            GameCore::PlayerTypes eBuilder) {
    auto& attributes = City::CManager::EditAttributes(pkPlot);
    const auto oldWonder = attributes.GetWonderType();
    const auto oldImprovement = pkPlot->GetImprovementType();
    bool result = false;
    if (oldWonder != eNewValue) {
        pkPlot->GetArea();
        const auto owner = pkPlot->GetOwner();
        if (oldImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
            SetImprovementPillaged(pkPlot, false, static_cast<GameCore::PlayerTypes>(-1));
            SetImprovementType(pkPlot, static_cast<GameCore::ImprovementTypes>(-1), eBuilder,
                               static_cast<GameCore::DirectionTypes>(-1), false);
        }
        const auto owningCity = attributes.GetOwningCity();
        auto* city = City::CManager::EditCity(owningCity);
        if (!city) {
            attributes.SetWonderType(static_cast<GameCore::BuildingTypes>(-1));
            return false;
        }
        if (eNewValue != static_cast<GameCore::BuildingTypes>(-1)) {
            const auto* building = Definitions::GetBuildingDefinitions().At(static_cast<unsigned int>(eNewValue));
            if (!building) return false;
            auto* district = city->GetDistricts().GetDistrictAt(pkPlot->GetIndex());
            const auto* canal = Definitions::GetDistrictDefinitions().Find(0x62f1b509);
            if (!district && canal) {
                city->EditBuildQueue().CreateDistrict(static_cast<GameCore::DistrictTypes>(static_cast<int>(canal->GetCollectionIndex())),
                                                      pkPlot->GetLocation(), 100);
                district = city->GetDistricts().GetDistrictAt(pkPlot->GetIndex());
            }
            if (!district) return false;
            attributes.SetWonderType(eNewValue);
            result = true;
            auto& visibility = Context::Globals::GetPlayerVisibility();
            if (!visibility.AreVisibilityUpdateMessagesDisabled()) {
                if (visibility.GetRevealedResourceType(Context::Globals::GetLocalObserver(), pkPlot->GetIndex()) != static_cast<GameCore::ResourceTypes>(-1))
                    Reporting::Event::Send(0x9aea8529, pkPlot->GetLocation(), 0);
            }
        } else {
            attributes.SetWonderType(eNewValue);
            result = true;
            const auto owningCity = attributes.GetOwningCity();
            auto* owningCityInstance = City::CManager::EditCity(owningCity);
            if (!owningCityInstance) return true;
            auto* district = owningCityInstance->EditDistricts().EditDistrictAt(pkPlot->GetIndex());
            const auto* canal = Definitions::GetDistrictDefinitions().Find(0x62f1b509);
            if (district && district->GetType() == static_cast<GameCore::DistrictTypes>(static_cast<int>(canal->GetCollectionIndex())))
                owningCityInstance->EditDistricts().Destroy(district);
        }
        return result;
    }
    return result;
}

// Linux XP2 RVA 0x2a3b270
bool Builder::CanBuildImprovement(GameCore::ImprovementTypes eImprovement, GameCore::PlayerTypes ePlayer,
                                  GameCore::UnitTypes eUnitType, bool bBuilderExistsOrBuildable) {
    const auto& improvement = Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(eImprovement));
    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(ePlayer);
        bool bFreePass = player.GetSpecialAllowedImprovement(eImprovement);
        if (!bFreePass) {
            for (const auto& city : player.GetCities().GetList()) {
                if (city.GetCityAllowedImprovement(eImprovement)) {
                    bFreePass = true;
                    break;
                }
            }
        }
        if (improvement->GetTraitReference() && !bFreePass) {
            const auto& config = Context::Globals::GetContext()->GetConfiguration();
            const auto civilizationType = config.GetPlayerConfiguration(static_cast<unsigned int>(ePlayer))
                                              .GetCivilizationTypeID();
            const auto* civilization = Definitions::GetCivilizationDefinitions().Find(
                static_cast<unsigned int>(civilizationType));
            const auto leaderType = config.GetPlayerConfiguration(static_cast<unsigned int>(ePlayer))
                                        .GetLeaderTypeID();
            const GameCore::Definition::LeaderReference leader = Definitions::GetLeaderDefinitions().Find(
                static_cast<unsigned int>(leaderType));
            if (!civilization) return false;
            if (!leader) return false;
            if (!civilization->GetTraitCollection().Contains(improvement->GetTraitReference()) &&
                !leader->GetTraitCollection().Contains(improvement->GetTraitReference())) return false;
        }
    }
    if (!bBuilderExistsOrBuildable) return true;
    const auto& validBuildUnits = improvement->GetValidBuildUnits();
    for (const auto& row : validBuildUnits) {
        if (!row) continue;
        const auto* unitInfo = row->GetUnitReference();
        if (!unitInfo) continue;
        const auto unitType = static_cast<GameCore::UnitTypes>(unitInfo->GetCollectionIndex());
        if (eUnitType != static_cast<GameCore::UnitTypes>(-1)) return eUnitType == unitType;
        if (player.GetUnits().CanEverTrain(unitType)) return true;
        for (const auto& unit : player.GetUnits())
            if (unit.GetType() == unitType) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a39530
void Builder::SetImprovementPillaged(int iX, int iY, bool bPillaged, GameCore::PlayerTypes ePillagingPlayer) {
    SetImprovementPillaged(Context::Globals::EditMap()->EditPlot(iX, iY), bPillaged, ePillagingPlayer);
}

} // namespace GameCore::Map::Improvement

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3d000
int Builder::GetNumImprovements(ImprovementTypes improvement, PlayerTypes player, ResourceTypes resource) const {
    const auto* map = Context::Globals::GetMap();
    int count = 0;
    for (int i = 0; i < map->GetPlotCount(); ++i) {
        const auto* plot = map->GetPlotUnchecked(i);
        if (player != PlayerTypes::NO_PLAYER && plot->GetOwner() != player) continue;
        if (resource != ResourceTypes::NO_RESOURCE &&
            Resource::Manager::GetVisibleResource(player, plot->GetResourceType()) != resource) continue;
        if (plot->GetImprovementType() == improvement) ++count;
    }
    return count;
}

} // namespace GameCore::Map::Improvement
