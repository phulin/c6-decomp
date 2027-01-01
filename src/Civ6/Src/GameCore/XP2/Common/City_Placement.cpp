#include <EASTL/vector.h>

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"

#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28bd1c0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, int iX, int iY, bool bCopyingCity) {
    if (IsValidLocation(pkInstance, iX, iY) == VALID_LOCATION) {
        const bool bIsUnserialzing = GameCore::Context::Globals::IsUnserializing();
        pkInstance->m_kLocation.edit().x = iX;
        pkInstance->m_kLocation.edit().y = iY;
        GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
        if (pkMap) {
            GameCore::Map::Plot::Instance * pkPlot = pkMap->EditPlot(iX, iY);
            if (pkPlot) {
                GameCore::Map::CityPlots & kMapCityPlots = pkMap->GetCityPlots();
                kMapCityPlots.SetPurchasedByCity(pkInstance->m_kLocation, pkInstance->GetOwner(), pkInstance->GetID());
                GameCore::Map::CityPlots & kWorkingCityPlots = pkMap->GetCityPlots();
                kWorkingCityPlots.SetWorkingCity(pkInstance->m_kLocation, pkInstance->GetOwner(), pkInstance->GetID());

                const GameCore::Definition::Feature * const & kFeatureDefinition =
                    GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(pkPlot->GetFeatureType()));
                if (kFeatureDefinition && kFeatureDefinition->IsRemovable()) {
                    GameCore::Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
                        pkPlot, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
                }

                GameCore::Reporting::Event::Send(0xfa5b1159,
                    pkInstance->GetComponentID(), pkPlot->GetLocation());
                GameCore::Rules::Appeal::Get().Update(pkPlot->GetLocation());
                GameCore::Player::Instance * pkPlayer = &GameCore::Context::Globals::GetPlayer(pkInstance->GetOwner());
                const GameCore::Configuration::Game::Instance * const pconfig = GameCore::Context::Globals::GetConfiguration();
                int iPopulation = GameCore::Player::Initializer::GetStartingOtherPopulation(*pconfig);
                if (pkPlayer->GetCities().GetCount() == 1) {
                    iPopulation = GameCore::Player::Initializer::GetStartingCapitalPopulation(*pconfig);
                    pkInstance->EditGrowth().ChangeHousingFromStartingEraModifier(
                        GameCore::Player::Initializer::GetStartingCapitalHousing(*pconfig));
                    pkInstance->EditGrowth().ChangeAmenitiesFromStartingEra(
                        GameCore::Player::Initializer::GetStartingCapitalAmenities(*pconfig));
                } else {
                    pkInstance->EditGrowth().ChangeHousingFromStartingEraModifier(
                        GameCore::Player::Initializer::GetStartingOtherHousing(*pconfig));
                    pkInstance->EditGrowth().ChangeAmenitiesFromStartingEra(
                        GameCore::Player::Initializer::GetStartingOtherAmenities(*pconfig));
                }

                const GameCore::ContinentTypes eCityContinent = pkPlot->GetContinentType();
                const GameCore::ContinentTypes eHomeContinent = pkPlayer->GetCities().GetHomeContinent();
                if (eCityContinent != eHomeContinent) {
                    if (eCityContinent != GameCore::ContinentTypes::NO_CONTINENT &&
                        eHomeContinent != GameCore::ContinentTypes::NO_CONTINENT) {
                        iPopulation += pkPlayer->GetCities().GetExtraStartingPopulationOffHomeContinent();
                    }
                }

                const GameCore::DistrictTypes eCityCenterDistrictType =
                    GameCore::Types::GetIndex(GameCore::DistrictTypes::DISTRICT_CITY_CENTER);
                if (eCityCenterDistrictType != GameCore::DistrictTypes::NO_DISTRICT &&
                    GameCore::Context::Globals::EditMap()->GetImprovementBuilder().SetDistrictType(
                        pkPlot, eCityCenterDistrictType, pkInstance->GetOwner())) {
                    GameCore::PlotCoord kDistrictLocation = pkPlot->GetLocation();
                    GameCore::District::Instance * pkDistrict = GameCore::City::CManager::EditDistrictAt(kDistrictLocation);
                    if (pkDistrict) {
                        GameCore::City::Manager::SetComplete(pkDistrict, true, true);
                        Placement::Set(pkDistrict, pkDistrict->GetLocation());
                        pkMap->GetCityPlots().SetValidDomains(pkPlot);
                    }
                }
                if (!pkInstance->HasDistrict()) return INVALID_LOCATION;
                pkInstance->ChangePopulation(iPopulation);
                if (!bIsUnserialzing) {
                    pkInstance->EditGrowth().DoFoundCity();
                    pkInstance->EditCulture().DoFoundCity();
                    pkInstance->EditCitizens().DoFoundCity();
                    pkInstance->EditBuildings().DoFoundCity();
                    pkInstance->EditBuildQueue().DoFoundCity();
                    pkInstance->EditTurnManager().DoFoundCity();
                }
                GameCore::Rules::Improvements::Get().UnitActivateImprovement(nullptr, pkPlot);
                GameCore::Context::Globals::EditPlayer(pkInstance->GetOwner()).EditDistricts().RecomputeAllCosts();
                if (GameCore::AI::IsActive() && pkInstance->HasCityBuildAI()) {
                    pkInstance->EditCityBuildAI().DoFoundCity();
                }
                if (!bIsUnserialzing && !bCopyingCity) {
                    GameCore::Player::Initializer::StartingBuildings(
                        *pconfig, *pkPlayer, pkInstance->GetLocation(), pkInstance, eCityCenterDistrictType);
                }

                GameCore::Rules::Cities::Get().EnumerateCityMinimumDistancePlots(pkInstance,
                    [](const GameCore::City::Instance * pkCity, const GameCore::Map::Plot::Instance * pkDistancePlot) {
                        if (pkDistancePlot->GetCityAttributes().GetOwningCity() != pkCity->GetComponentID()) {
                            GameCore::Reporting::Event::Send(
                                GameCore::Reporting::Event::Type(0x24a71ff8, 0xaa44375e),
                                pkCity->GetComponentID(), pkDistancePlot->GetLocation());
                        }
                    });
                pkInstance->EditCitizens().AssignCitizens();

                if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
                    const GameCore::RevealedState eVisState = GameCore::Context::Globals::GetLocalPlayerVisibility()
                        .GetRevealedState(pkPlot->GetLocation());
                    if (eVisState != GameCore::RevealedState::NOT_REVEALED) {
                        GameCore::Reporting::Event::Send(0x1d355e83,
                            pkInstance->GetComponentID(), static_cast<int>(eVisState));
                    }
                }

                GameCore::Rules::Placement::ExpelOptions kExpelOptions;
                kExpelOptions.eOnFailureAction = GameCore::Rules::Placement::ExpelOptions::KILL_ON_FAILURE;
                kExpelOptions.eMapLayer = static_cast<GameCore::Map::UnitLayers>(-1);
                GameCore::Rules::Placement::Get().ExpelFromPlot(pkPlot->GetLocation(), &kExpelOptions);
                GameCore::Reporting::Event::Send(0x2b1ba0f8,
                    pkInstance->GetComponentID(), pkPlot->GetLocation());
            }
        }
        return VALID_LOCATION;
    }
    return INVALID_LOCATION;
}

// Linux XP2 RVA 0x28bd810
void Placement::Remove(GameCore::City::Instance * pkInstance) {
    const GameCore::PlotCoord kLoc = pkInstance->m_kLocation.get();
    pkInstance->m_kLocation.edit().x = -9999;
    pkInstance->m_kLocation.edit().y = -9999;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return;
    GameCore::Map::Plot::Instance * pkPlot = pkMap->EditPlot(kLoc.x, kLoc.y);
    if (!pkPlot) return;
    const GameCore::Player::CityID kCityID = pkInstance->GetComponentID();
    pkInstance->EditBuildQueue().RemoveAll();
    pkInstance->EditBuildings().RemoveAllBuildings();
    pkInstance->EditDistricts().DestroyAll();
    GameCore::Map::CityPlots & kMapCityPlots = GameCore::Context::Globals::EditMap()->GetCityPlots();
    {
        eastl::vector<int, eastl::allocator> kPlots;
        kMapCityPlots.GetPurchasedPlots(pkInstance->GetComponentID(), kPlots);
        for (int kCityPlot : kPlots) {
            GameCore::Map::Plot::Instance * pkPurchasedPlot = pkMap->EditPlot(kCityPlot);
            if (pkPurchasedPlot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
                pkMap->GetImprovementBuilder().SetImprovementType(pkPurchasedPlot,
                    static_cast<GameCore::ImprovementTypes>(-1), static_cast<GameCore::PlayerTypes>(-1),
                    static_cast<GameCore::DirectionTypes>(-1), false);
            }
        }
    }
    GameCore::Reporting::Event::Send(0x1d355e83, kCityID, 0);
    GameCore::Reporting::Event::Send(0x53f22816, kCityID);
    kMapCityPlots.Clear(kCityID);
    if (pkPlot->IsCoastalLand(-1) && pkPlot->HasCityAttributes()) {
        pkMap->GetCityPlots().SetValidDomains(pkPlot);
    }
}

// Linux XP2 RVA 0x28bd7a0
GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidLocation(GameCore::City::Instance * pkInstance, int iX, int iY) {
    const GameCore::PlotCoord kPrevLocation = pkInstance->GetLocation();
    if (kPrevLocation.IsValid()) return INVALID_LOCATION;
    return IsValidFoundLocation(pkInstance->GetOwner(), iX, iY) ? VALID_LOCATION : INVALID_LOCATION;
}

// Linux XP2 RVA 0x28bda20
GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidFoundLocation(GameCore::PlayerTypes ePlayer, int iX, int iY) {
    const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
    if (pkMap) {
        const GameCore::Map::Plot::Instance * pkPlot = pkMap->GetPlot(iX, iY);
        if (!pkPlot) return INVALID_LOCATION;
        if (pkPlot->IsImpassable()) return INVALID_LOCATION;
        if (pkPlot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1)) {
            const GameCore::Definition::Feature * const & kFeatureDefinition =
                GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(pkPlot->GetFeatureType()));
            if (!kFeatureDefinition->IsSettlement()) return INVALID_LOCATION;
        }
        if (pkPlot->IsDistrict()) return INVALID_LOCATION;
        if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
            GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
            if (pkPlot->IsOwned() && pkPlot->GetOwner() != kPlayer.GetID()) return INVALID_LOCATION;
        } else if (pkPlot->IsOwned()) {
            return INVALID_LOCATION;
        }
        if (pkPlot->IsWater()) return INVALID_LOCATION;
        if (GameCore::Rules::Cities::Get().FindCityWithinMinimumDistanceToCity(pkPlot).IsValid())
            return INVALID_LOCATION;
        const int iRange = GameCore::Context::Globals::GetParameters()->CITY_MIN_RANGE();
        {
            for (int iDX = -iRange; iDX <= iRange; ++iDX) {
                for (int iDY = -iRange; iDY <= iRange; ++iDY) {
                    const GameCore::Map::Plot::Instance * pLoopPlot =
                        pkMap->GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), iDX, iDY, iRange);
                    if (!pLoopPlot || !pLoopPlot->IsCity()) continue;
                    if (pLoopPlot->GetLandmass() == pkPlot->GetLandmass()) return INVALID_LOCATION;
                    const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
                    if (pkMap->GetPlotDistance(pLoopPlot->GetLocation(), kPlotLocation) < iRange) return INVALID_LOCATION;
                }
            }
        }
        return VALID_LOCATION;
    }
    return INVALID_LOCATION;
}

// Linux XP2 RVA 0x28bdc60
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, int iX, int iY) {
    const bool bIsUnserialzing = GameCore::Context::Globals::IsUnserializing();
    const GameCore::City::Instance * pkCity = pkInstance->GetCity();
    if (pkCity) {
        const int iPercentComplete = pkInstance->IsComplete() ? 100 : pkCity->GetBuildQueue().GetPercentComplete(pkInstance->GetType());
        GameCore::Reporting::Event::Send(0xc3183902,
            pkInstance->GetComponentID(), pkInstance->GetLocation(), iPercentComplete, 0);
        if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
            const GameCore::RevealedState eVisState = GameCore::Context::Globals::GetLocalPlayerVisibility()
                .GetRevealedState(iX, iY);
            if (eVisState != GameCore::RevealedState::NOT_REVEALED) {
                GameCore::Reporting::Event::Send(0x28d6ebbe,
                    pkInstance->GetComponentID(), static_cast<int>(eVisState));
            }
        }
        return VALID_LOCATION;
    }
    return INVALID_LOCATION;
}

} // namespace GameCore::City
