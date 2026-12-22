#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Adjacent_AppealYieldChange.hpp"
#include "GameCore/Definition/Building_CitizenYieldChange.hpp"
#include "GameCore/Definition/Building_CitizenYieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/District_CitizenYieldChange.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_AdjacentYield.hpp"
#include "GameCore/Definition/Feature_AdjacentYieldReferenceCollection.hpp"
#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_YieldChange.hpp"
#include "GameCore/Definition/Improvement_YieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Resource_YieldChange.hpp"
#include "GameCore/Definition/Resource_YieldChangeReferenceCollection.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Terrain_YieldChange.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/River/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "Types/Vector.inl"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
}

// Linux XP2 RVA 0x2bf5a90
void GameCore::Rules::Yields::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5a00
bool Instance::IsKindOf(uint type) const {
    if (type == 0x83626bbf) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bf5a20
bool Instance::IsFinalKindOf(uint type) const { return type == 0x83626bbf; }

// Linux XP2 RVA 0x2bf6bc0
uint Instance::GetID() const { return 0x83626bbf; }

} // namespace GameCore::Rules::Yields

namespace GameCore::Rules::Yields {

// Linux XP2 RVA 0x2bf5a30
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Yields

// Linux XP2 RVA 0x2bf5a70
void GameCore::Rules::Yields::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Yields {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf5970
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Yield.cpp",
            61, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf59f0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf5a60
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf5a80
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf5aa0
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf5ad0
int Instance::GetYield(const GameCore::Map::Plot::Instance * pkPlot,
                       GameCore::YieldTypes eYield,
                       GameCore::PlayerTypes eObservingPlayer,
                       bool natureOnly) {
    int iValue = 0;
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) {
        pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    }

    const int iYield = static_cast<int>(eYield);
    const GameCore::PlayerTypes eOwner = pkPlot->GetCityAttributes().GetPlayer();
    GameCore::PlayerTypes ePlayer = eObservingPlayer;
    if (eOwner != GameCore::PlayerTypes::NO_PLAYER) {
        ePlayer = eOwner;
    }
    if (pkPlot->GetCityAttributes().GetWonderType() != GameCore::BuildingTypes::NO_BUILDING) {
        return iValue;
    }
    if (pkPlot->IsImpassable()) {
        if (pkPlot->GetOwner() == GameCore::PlayerTypes::NO_PLAYER) {
            return iValue;
        }
        const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
        if (!kPlayer.GetTerrainWorkImpassable(pkPlot->GetTerrainType())) {
            return iValue;
        }
    }

    if (!pkPlot->IsCity() && pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes::NO_DISTRICT) {
        if (natureOnly || !pkPlot->GetCityAttributes().IsDistrictComplete()) {
            return iValue;
        }
        const GameCore::Definition::District * pkDistrictRef =
            GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(pkPlot->GetCityAttributes().GetDistrictType()));
        if (!pkDistrictRef) {
            return iValue;
        }
        const GameCore::Definition::District_CitizenYieldChangeReferenceCollection & kDistrictCitizenYieldChanges =
            pkDistrictRef->GetCitizenYieldChangesReference();
        for (const GameCore::Definition::District_CitizenYieldChange * const & yieldChange : kDistrictCitizenYieldChanges) {
            if (yieldChange) {
                const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType(yieldChange->GetYieldTypeHash());
                if (eLoopYield == eYield) {
                    iValue += yieldChange->GetYieldChange();
                }
            }
        }

        const GameCore::Player::CityID kOwningCity = pkPlot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * const pkOwningCity = GameCore::City::CManager::GetCity(kOwningCity);
        if (pkOwningCity) {
            ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::DefaultInline<GameCore::BuildingTypes, 3, 1, 0> > kPlotBuildings;
            const GameCore::City::Buildings & kBuildings = pkOwningCity->GetBuildings();
            kBuildings.GetBuildingsAtLocation(pkPlot->GetIndex(), kPlotBuildings);
            for (GameCore::BuildingTypes ePlotBuilding : kPlotBuildings) {
                const GameCore::Definition::Building * pkBuildingRef =
                    GameCore::Definitions::GetBuildingDefinitions().Find(static_cast<uint>(ePlotBuilding));
                const GameCore::Definition::Building_CitizenYieldChangeReferenceCollection & kBuildingCitizenYieldChanges =
                    pkBuildingRef->GetCitizenYieldChangesReference();
                for (const GameCore::Definition::Building_CitizenYieldChange * const & yieldChange : kBuildingCitizenYieldChanges) {
                    if (yieldChange) {
                        const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType(yieldChange->GetYieldTypeHash());
                        if (eLoopYield == eYield) {
                            iValue += yieldChange->GetYieldChange();
                        }
                    }
                }
            }
        }
        return iValue;
    }

    const GameCore::TerrainTypes eTerrain = pkPlot->GetTerrainType();
    if (eTerrain != GameCore::TerrainTypes::NO_TERRAIN) {
        const GameCore::Definition::Terrain * pkTerrainDef = GameCore::Definitions::GetTerrainDefinitions().At(static_cast<uint>(eTerrain));
        const GameCore::Definition::DefinitionCollection<GameCore::Definition::Terrain_YieldChange> & kTerrainYieldChanges =
            GameCore::Definitions::GetTerrain_YieldChangeDefinitions();
        for (auto it = kTerrainYieldChanges.begin(); it != kTerrainYieldChanges.end(); ++it) {
            if (pkTerrainDef->GetTerrainTypeHash() != (*it)->GetTerrainTypeHash()) {
                continue;
            }
            const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType((*it)->GetYieldTypeHash());
            if (eLoopYield != eYield) {
                continue;
            }
            int iMultiplier = 1;
            for (int iI = 0; iI < 6; ++iI) {
                const GameCore::Map::Plot::Instance * pAdjacentPlot =
                    kMap.GetAdjacentPlot(pkPlot->GetX(), pkPlot->GetY(), static_cast<GameCore::DirectionTypes>(iI));
                if (pAdjacentPlot && pAdjacentPlot->GetFeatureType() != GameCore::FeatureTypes::NO_FEATURE) {
                    const GameCore::Definition::Feature * const & kFeature =
                        GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(pAdjacentPlot->GetFeatureType()));
                    if (kFeature->IsDoubleAdjacentTerrainYield()) {
                        iMultiplier = 2;
                    }
                }
            }
            iValue = (*it)->GetYieldChange() * iMultiplier;
            break;
        }
    }

    const GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
    if (eFeature != GameCore::FeatureTypes::NO_FEATURE) {
        const GameCore::Definition::Feature * pkFeatureDef = GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(eFeature));
        if (pkFeatureDef->IsNaturalWonder()) {
            iValue = 0;
        }
        const GameCore::Definition::DefinitionCollection<GameCore::Definition::Feature_YieldChange> & kFeatureYieldChanges =
            GameCore::Definitions::GetFeature_YieldChangeDefinitions();
        for (auto featIt = kFeatureYieldChanges.begin(); featIt != kFeatureYieldChanges.end(); ++featIt) {
            if (pkFeatureDef->GetFeatureTypeHash() != (*featIt)->GetFeatureTypeHash()) {
                continue;
            }
            const GameCore::YieldTypes eLoopYield = GameCore::Definition::Utility::NameToYieldType((*featIt)->GetYieldTypeHash());
            if (eLoopYield == eYield) {
                iValue += (*featIt)->GetYieldChange();
                break;
            }
        }
    }
    GameCore::Map::Feature::Manager & kFeatureManager = GameCore::Map::Feature::Manager::Edit();
    iValue += kFeatureManager.GetPlotYield(pkPlot->GetIndex(), eYield);

    const GameCore::ResourceTypes eResource = GameCore::Map::Resource::Manager::GetVisibleResource(ePlayer, pkPlot->GetResourceType());
    if (eResource != GameCore::ResourceTypes::NO_RESOURCE) {
        const GameCore::Definition::Resource * pkResourceDef = GameCore::Definitions::GetResourceDefinitions().At(static_cast<uint>(eResource));
        const GameCore::Definition::Resource_YieldChangeReferenceCollection & kResourceYieldChanges =
            pkResourceDef->GetYieldChangeCollection();
        for (const GameCore::Definition::Resource_YieldChange * const & resourceYield : kResourceYieldChanges) {
            if (!resourceYield) {
                continue;
            }
            const GameCore::Definition::Yield * pYield = resourceYield->GetYieldReference();
            if (pYield && pYield->GetCollectionIndex() == static_cast<uint>(iYield)) {
                iValue += resourceYield->GetYieldChange();
                break;
            }
        }
    }

    if (!natureOnly) {
        const GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
        if (eImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT && !pkPlot->IsImprovementPillaged()) {
            const GameCore::Definition::Improvement * pkImprovementDef =
                GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovement));
            const GameCore::Definition::Improvement_YieldChangeReferenceCollection & kImprovementYieldChanges =
                pkImprovementDef->GetYieldChanges();
            for (const GameCore::Definition::Improvement_YieldChange * const & improvementYield : kImprovementYieldChanges) {
                const GameCore::Definition::Yield * pYield = improvementYield->GetYieldReference();
                if (pYield && pYield->GetCollectionIndex() == static_cast<uint>(iYield)) {
                    iValue += kMap.GetImprovementYields().GetYieldFrom(eImprovement, eYield, pkPlot, nullptr);
                    break;
                }
            }

            const GameCore::YieldTypes eYieldFromAppeal =
                GameCore::Definition::Utility::NameToYieldType(pkImprovementDef->GetYieldFromAppealHash());
            const int iPercent = pkImprovementDef->GetYieldFromAppealPercent();
            if (eYieldFromAppeal == eYield) {
                FixedPointT<8> xYield(pkPlot->GetAppeal() * iPercent / 100);
                iValue += xYield.AsInt();
            }

            const GameCore::Definition::Yield * pYieldDef = GameCore::Definitions::GetYieldDefinitions().At(static_cast<uint>(eYield));
            const GameCore::Map::Improvement::Instance & rImprovement = pkPlot->GetImprovement();
            if (pYieldDef && rImprovement.IsValid()) {
                const Data::TypedVariant * pYieldsMap = rImprovement.GetProperties().FindVariant(0x877b95f0);
                if (pYieldsMap) {
                    const Data::TypedVariantMap * pYieldsThing = *pYieldsMap;
                    if (pYieldsThing) {
                        const Data::TypedVariant * pkValue = pYieldsThing->FindVariant(pYieldDef->GetYieldTypeHash());
                        if (pkValue) {
                            iValue += static_cast<int>(*pkValue);
                        }
                    }
                }
            }
        }

        if (pkPlot->IsCity()) {
            if (eYield == GameCore::YIELD_FOOD) {
                const int iMinimum = GameCore::Context::Globals::GetParameters()->YIELD_FOOD_CITY_TERRAIN_REPLACE();
                if (iValue < iMinimum) {
                    iValue = iMinimum;
                }
            } else if (eYield == GameCore::YIELD_PRODUCTION) {
                const int iMinimum = GameCore::Context::Globals::GetParameters()->YIELD_PRODUCTION_CITY_TERRAIN_REPLACE();
                if (iValue < iMinimum) {
                    iValue = iMinimum;
                }
            }
        }
        const GameCore::Map::CityPlots & cityPlots = kMap.GetCityPlots();
        const GameEffects::PlotYieldData * plotYieldData = cityPlots.GetPlotYieldData(pkPlot->GetIndex());
        if (plotYieldData) {
            iValue += plotYieldData->GetPlotYield(eYield);
        }
    }

    for (int dir = 0; dir < 6; ++dir) {
        const GameCore::Map::Plot::Instance * neighbor =
            kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(dir));
        if (!neighbor) {
            continue;
        }
        const GameCore::FeatureTypes eNeighborFeature = neighbor->GetFeatureType();
        if (eNeighborFeature != GameCore::FeatureTypes::NO_FEATURE) {
            const GameCore::Definition::Feature * pkNeighborFeatureDef =
                GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(eNeighborFeature));
            const GameCore::Definition::Feature_AdjacentYieldReferenceCollection & kAdjacentFeatureYield =
                pkNeighborFeatureDef->GetAdjacentYields();
            for (const GameCore::Definition::Feature_AdjacentYield * const & featureYield : kAdjacentFeatureYield) {
                const GameCore::Definition::Yield * pYield = featureYield->GetYieldReference();
                if (pYield && pYield->GetCollectionIndex() == static_cast<uint>(iYield)) {
                    const int iChange = featureYield->GetYieldChange();
                    iValue += iChange;
                }
            }
        }

        const GameCore::Definition::District * pDistrictDef =
            GameCore::Definitions::GetDistrictDefinitions().Find(static_cast<uint>(neighbor->GetCityAttributes().GetDistrictType()));
        if (pDistrictDef && !natureOnly) {
            const GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection & kAdjacent_AppealYieldChanges =
                pDistrictDef->GetAdjacencyAppealYieldChanges();
            const GameCore::City::Instance * const pkOwningCity =
                GameCore::City::CManager::GetCity(neighbor->GetCityAttributes().GetOwningCity());
            if (pkOwningCity && pkOwningCity->GetOwner() == pkPlot->GetOwner()) {
                for (const GameCore::Definition::Adjacent_AppealYieldChange * appealYield : kAdjacent_AppealYieldChanges) {
                    const GameCore::Definition::Yield * pYield = appealYield->GetYieldReference();
                    if (!pYield || pYield->GetCollectionIndex() != static_cast<uint>(iYield)) {
                        continue;
                    }
                    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes::NO_IMPROVEMENT
                        && appealYield->IsUnimproved()) {
                        continue;
                    }
                    const GameCore::Definition::Building * pReqBuilding =
                        GameCore::Definitions::GetBuildingDefinitions().Find(appealYield->GetBuildingTypeHash());
                    if (pReqBuilding) {
                        const GameCore::City::Buildings & buildings = pkOwningCity->GetBuildings();
                        if (buildings.GetBuildingLocation(static_cast<GameCore::BuildingTypes>(pReqBuilding->GetCollectionIndex()))
                                != neighbor->GetIndex()
                            || buildings.IsPillaged(static_cast<GameCore::BuildingTypes>(pReqBuilding->GetCollectionIndex()))) {
                            continue;
                        }
                    }
                    const int iAppeal = pkPlot->GetAppeal();
                    if (iAppeal >= appealYield->GetMinimumValue()
                        && iAppeal <= appealYield->GetMaximumValue()) {
                        iValue += appealYield->GetYieldChange();
                    }
                }
            }
        }
    }

    if (!natureOnly) {
        const GameCore::Player::Manager & playerManager = GameCore::Player::Manager::Get();
        if (playerManager.IsValid(ePlayer) && pkPlot->GetResourceType() != GameCore::ResourceTypes::NO_RESOURCE) {
            const GameCore::Player::Instance * pkPlayer = playerManager.GetValidPlayer(ePlayer);
            if (pkPlayer) {
                iValue += pkPlayer->GetGreatPeoplePoints().CalculateYieldChangePerEarnedGreatPersonClassOnResource(
                    eYield, pkPlot->GetResourceType());
            }
        }

        const GameCore::Player::CityID kPlotCity = pkPlot->GetCityAttributes().GetOwningCity();
        if (kPlotCity != GameCore::Player::CityID()) {
            const GameCore::City::Instance * const pCity = GameCore::City::CManager::GetCity(kPlotCity);
            if (pCity) {
                if (pCity->GetYieldPerFlood(eYield) > 0) {
                    FixedPointT<8> xFloodValue(0);
                    const GameCore::Map::River::Manager & kRiverManager = GameCore::Map::River::Manager::Get();
                    const int iPlotIndex = pkPlot->GetIndex();
                    const GameCore::NamedRiverTypes eRiverType = kRiverManager.GetRiverForFloodplain(iPlotIndex);
                    const GameCore::Map::River::Instance * pkRiver = kRiverManager.GetRiver(eRiverType);
                    if (pkRiver) {
                        GameCore::Map::Feature::Manager::Edit();
                        const int iNumFloods = pkRiver->GetFloods(static_cast<GameCore::RandomEventSeverityTypes>(-1));
                        iValue += iNumFloods * pCity->GetYieldPerFlood(eYield);
                    }
                }

                const GameCore::TerrainTypes eCityTerrain = pkPlot->GetTerrainType();
                if (pCity->HasCityTerrainAdjacentImprovementModifier(eCityTerrain, eYield)) {
                    for (int dir = 0; dir < 6; ++dir) {
                        const GameCore::Map::Plot::Instance * neighbor =
                            kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(dir));
                        if (neighbor && neighbor->GetOwner() == pkPlot->GetOwner()) {
                            const GameCore::ImprovementTypes eImprovement = neighbor->GetImprovementType();
                            if (eImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
                                iValue += pCity->GetCityTerrainAdjacentImprovementModifier(eCityTerrain, eImprovement, eYield).AsInt();
                            }
                        }
                    }
                }

                if (pkPlot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
                    const GameCore::ImprovementTypes eImprovement = pkPlot->GetImprovementType();
                    if (pCity->GetYieldPerTerrainClassCitiesImprovement(eYield, eImprovement) > 0) {
                        const GameCore::Player::Instance & kPlayer =
                            GameCore::Context::Globals::GetPlayer(pkPlot->GetOwner());
                        const int iYieldPerTerrainClassCitiesImprovement =
                            pCity->GetYieldPerTerrainClassCitiesImprovement(eYield, eImprovement);
                        iValue += kPlayer.GetStats().GetNumDifferentTerrainTypesForCities()
                            * iYieldPerTerrainClassCitiesImprovement;
                    }
                }
            }
        }
    }

    const GameCore::Game::Climate::Manager & kClimateManager = GameCore::Game::Climate::Manager::Get();
    if (eYield == GameCore::YIELD_FOOD
        && kClimateManager.GetDroughtModel().GetActiveDroughtTypeAtPlot(pkPlot->GetIndex())
            != GameCore::RandomEventTypes::NO_RANDOM_EVENT) {
        bool bMitigated = false;
        const GameCore::PlayerTypes ePlotOwner = pkPlot->GetOwner();
        if (ePlotOwner != GameCore::PlayerTypes::NO_PLAYER) {
            const GameCore::City::Instance * pkCity =
                GameCore::City::CManager::GetCity(pkPlot->GetCityAttributes().GetOwningCity());
            if (pkCity) {
                bMitigated = pkCity->GetGrowth().HasDroughtPrevention();
            }
        }
        if (!bMitigated) {
            const int iFoodLoss = GameCore::Context::Globals::GetParameters()->DROUGHT_FOOD_LOSS_PER_TILE();
            iValue -= iFoodLoss;
            if (iValue < 0) {
                iValue = 0;
            }
        }
    }
    return iValue;
}

// Linux XP2 RVA 0x2bf6880
int Instance::GetAdjacencyYield(const GameCore::Map::Plot::Instance * pkPlot,
                                GameCore::PlayerTypes ePlayer,
                                GameCore::IDType cityID,
                                GameCore::DistrictTypes eDistrict,
                                GameCore::YieldTypes eYield) {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) {
        pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    }
    return kMap.GetImprovementYields().GetPlayerYieldFrom(ePlayer, cityID, eDistrict, eYield, pkPlot, nullptr);
}

} // namespace GameCore::Rules::Yields
