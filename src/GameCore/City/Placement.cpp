#include "GameCore/Player/ComponentID.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Placement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/TurnManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Initializer.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.inl"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Types/Functions.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28bd1c0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, int iX, int iY, bool bCopyingCity) {
    if (IsValidLocation(pkInstance, iX, iY) != VALID_LOCATION) return INVALID_LOCATION;
    const bool bIsUnserialzing = GameCore::Context::Globals::IsUnserializing();
    pkInstance->m_kLocation.edit().x = iX;
    pkInstance->m_kLocation.edit().y = iY;
    GameCore::Map::Instance * pkMap = GameCore::Context::Globals::EditMap();
    if (!pkMap) return VALID_LOCATION;
    GameCore::Map::Plot::Instance * pkPlot = pkMap->EditPlot(iX, iY);
    if (!pkPlot) return VALID_LOCATION;
    GameCore::Map::CityPlots & kMapCityPlots = pkMap->GetCityPlots();
    kMapCityPlots.SetPurchasedByCity(pkInstance->m_kLocation.get(), pkInstance->GetOwner(), pkInstance->GetID());
    GameCore::Map::CityPlots & kWorkingCityPlots = pkMap->GetCityPlots();
    kWorkingCityPlots.SetWorkingCity(pkInstance->m_kLocation.get(), pkInstance->GetOwner(), pkInstance->GetID());

    const GameCore::Definition::Feature * const & kFeatureDefinition =
        GameCore::Definitions::GetFeatureDefinitions().Find(static_cast<uint>(pkPlot->GetFeatureType()));
    if (kFeatureDefinition && kFeatureDefinition->IsRemovable()) {
        GameCore::Context::Globals::EditMap()->GetTerrainBuilder().SetFeatureType(
            pkPlot, static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::DirectionTypes>(-1));
    }

    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xfa5b1159),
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
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x1d355e83),
                pkInstance->GetComponentID(), static_cast<int>(eVisState));
        }
    }

    GameCore::Rules::Placement::ExpelOptions kExpelOptions;
    kExpelOptions.eOnFailureAction = GameCore::Rules::Placement::ExpelOptions::KILL_ON_FAILURE;
    kExpelOptions.eMapLayer = static_cast<GameCore::Map::UnitLayers>(-1);
    GameCore::Rules::Placement::Get().ExpelFromPlot(pkPlot->GetLocation(), &kExpelOptions);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x2b1ba0f8),
        pkInstance->GetComponentID(), pkPlot->GetLocation());
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x2a5c7a0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::City::Instance * pkInstance, const GameCore::PlotCoord & kWhere, bool bCopyingCity) {
    return Set(pkInstance, kWhere.x, kWhere.y, bCopyingCity);
}

// Linux XP2 RVA 0x28bdc60
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, int iX, int iY) {
    const bool bIsUnserialzing = GameCore::Context::Globals::IsUnserializing();
    const GameCore::City::Instance * pkCity = pkInstance->GetCity();
    if (!pkCity) return INVALID_LOCATION;
    int iPercentComplete = 100;
    if (!pkInstance->IsComplete()) {
        iPercentComplete = pkCity->GetBuildQueue().GetPercentComplete(pkInstance->GetType());
    }
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0xc3183902),
        pkInstance->GetComponentID(), pkInstance->GetLocation(), iPercentComplete, 0);
    if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
        const GameCore::RevealedState eVisState = GameCore::Context::Globals::GetLocalPlayerVisibility()
            .GetRevealedState(iX, iY);
        if (eVisState != GameCore::RevealedState::NOT_REVEALED) {
            GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x28d6ebbe),
                pkInstance->GetComponentID(), static_cast<int>(eVisState));
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x28607a0
GameCore::City::Placement::PLACEMENT_RESULT Placement::Set(GameCore::District::Instance * pkInstance, const GameCore::PlotCoord & kWhere) {
    return Set(pkInstance, kWhere.x, kWhere.y);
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
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x1d355e83), kCityID, 0);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x53f22816), kCityID);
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
    if (!pkMap) return INVALID_LOCATION;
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
    if (iRange >= -iRange) {
        for (int iDX = -iRange; iDX <= iRange; ++iDX) {
            for (int iDY = -iRange; iDY <= iRange; ++iDY) {
                const GameCore::Map::Plot::Instance * pLoopPlot =
                    pkMap->GetPlotFromDeltaWithRangeCheck(pkPlot->GetLocation(), iDX, iDY, iRange);
                if (!pLoopPlot || !pLoopPlot->IsCity()) continue;
                if (pLoopPlot->GetLandmass() == pkPlot->GetLandmass()) return INVALID_LOCATION;
                const GameCore::PlotCoord kLoopLocation = pLoopPlot->GetLocation();
                const GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
                if (pkMap->GetPlotDistance(kLoopLocation, kPlotLocation) < iRange) return INVALID_LOCATION;
            }
        }
    }
    return VALID_LOCATION;
}

// Linux XP2 RVA 0x21269c0
GameCore::City::Placement::PLACEMENT_RESULT Placement::IsValidFoundLocation(GameCore::PlayerTypes ePlayer, const GameCore::PlotCoord & kWhere) {
    return IsValidFoundLocation(ePlayer, kWhere.x, kWhere.y);
}

// Linux XP2 RVA 0x28bcf00
Placement::Parameters::Parameters(const PlotCoord& kWhere) : m_kWhere(kWhere) {}

} // namespace GameCore::City
