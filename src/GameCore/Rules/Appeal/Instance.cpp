#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Rules/Appeal/Instance.cpp.h"

// Linux XP2 RVA 0x2bd3580
void GameCore::Rules::Appeal::Instance::InitializePostLoad() {
}

// Linux XP2 RVA 0x2bd3560
void GameCore::Rules::Appeal::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Appeal {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd3460
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Appeal.cpp",
            42, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd34e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd34f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0x997e7b28) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bd3510
bool Instance::IsFinalKindOf(uint type) const { return type == 0x997e7b28; }

// Linux XP2 RVA 0x2bd3520
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd3550
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd3570
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bd3590
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd3de0
uint Instance::GetID() const { return 0x997e7b28; }

// Linux XP2 RVA 0x2bd35c0
int Instance::GetAppeal(const GameCore::Map::Plot::Instance* plot) {
    int total = 0;
    const auto* attributes = &plot->GetCityAttributes();
    const auto* city = GameCore::City::CManager::GetCity(attributes->GetOwningCity());
    if (city) total += city->GetGrowth().GetExtraAppeal();
    if (plot->IsNaturalWonder()) {
        total += 5;
        return total;
    }
    if (plot->IsWater()) return 0;
    if (plot->IsMountain()) {
        total += 4;
        return total;
    }
    if (plot->IsRiver() || plot->IsLake()) ++total;
    if (city) {
        const auto* district = GameCore::City::CManager::GetDistrict(attributes->GetDistrict());
        if (district && district->IsComplete() && district->IsPillaged()) --total;
    }
    if (plot->IsImprovementPillaged()) --total;

    // Linux XP2 RVA 0x2bd3ab0
    const auto accumulateAdjacent = [&total](const GameCore::Map::Plot::Instance* adjacent) {
        const auto& adjacentAttributes = adjacent->GetCityAttributes();
        const auto* district = GameCore::City::CManager::GetDistrict(adjacentAttributes.GetDistrict());
        const auto* adjacentCity = GameCore::City::CManager::GetCity(adjacentAttributes.GetOwningCity());
        if (district && adjacentCity) {
            const auto districtType = district->GetType();
            const auto* definition = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType));
            if (definition) {
                const auto wonder = adjacentAttributes.GetWonderType();
                if (wonder != GameCore::BuildingTypes::NO_BUILDING) {
                    if (adjacentCity->GetBuildings().HasBuilding(wonder)) total += definition->GetAppeal();
                } else if (district->IsComplete()) {
                    total += definition->GetAppeal();
                    if (district->IsPillaged()) --total;
                }
            }
        }

        const auto feature = adjacent->GetFeatureType();
        if (feature != GameCore::FeatureTypes::NO_FEATURE) {
            const auto* definition = GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature));
            if (definition) {
                total += definition->GetAppeal();
                if (adjacentCity) total += adjacentCity->GetGrowth().GetFeatureAppealModifier(feature);
            }
        }
        const auto terrain = adjacent->GetTerrainType();
        if (terrain != GameCore::TerrainTypes::NO_TERRAIN) {
            const auto* definition = GameCore::Definitions::GetTerrainDefinitions().At(static_cast<uint>(terrain));
            if (definition) total += definition->GetAppeal();
        }
        if (adjacent->IsImprovementPillaged()) --total;
        const auto improvement = adjacent->GetImprovementType();
        if (improvement != GameCore::ImprovementTypes::NO_IMPROVEMENT) {
            const auto* definition = GameCore::Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement));
            if (definition) total += definition->GetAppeal();
        }
        if (adjacentCity) {
            const auto owner = adjacentCity->GetOwner();
            const auto* governor = GameCore::Player::Governors::Get(owner).GetAssignedGovernor(adjacentCity);
            if (governor && governor->IsEstablished()) {
                const auto bonus = governor->GetFeatureNoImprovementAppealModifier();
                if (feature != GameCore::FeatureTypes::NO_FEATURE &&
                    improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT && bonus > 0)
                    total += governor->GetFeatureNoImprovementAppealModifier();
            }
        }
    };
    GameCore::Map::GetInstance().IterateRing(plot, 1, accumulateAdjacent);

    if (plot->HasFeatureBeenAdded()) return total;
    const auto feature = plot->GetFeatureType();
    const auto owner = plot->GetOwner();
    if (feature == GameCore::FeatureTypes::NO_FEATURE || owner == GameCore::PlayerTypes::NO_PLAYER) return total;
    const auto* featureDefinition = GameCore::Definitions::GetFeatureDefinitions().At(static_cast<uint>(feature));
    if (!featureDefinition) return total;
    const auto* civic = featureDefinition->GetAddCivicReference();
    if (!civic) return total;
    const auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(owner);
    const auto& culture = player.GetCulture();
    if (culture.HasCivic(static_cast<GameCore::CivicTypes>(civic->GetCollectionIndex())) ||
        culture.HasFeaturesModifiedUnlock(feature)) ++total;
    return total;
}

// Linux XP2 RVA 0x2bd37f0
void Instance::UpdateOnly(GameCore::Map::Plot::Instance* plot) {
    if (!plot) return;
    const int value = GetAppeal(plot);
    if (value == plot->GetCachedAppeal()) return;
    plot->SetAppeal(value);
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlotAppealChanged.Dispatch(plot, value);
    GameCore::Reporting::Event::Send(0x359703a2, plot->GetLocation());
}

// Linux XP2 RVA 0x2bd3870
void Instance::Update(GameCore::Map::Plot::Instance* plot) {
    if (!plot) return;
    UpdateOnly(plot);
    const auto center = plot->GetLocation();
    auto& map = GameCore::Map::EditInstance();
    for (int direction = 0; direction < 6; ++direction) {
        const auto location = map.GetAdjacentPlotLocation(center, static_cast<GameCore::DirectionTypes>(direction));
        if (location.IsValid()) UpdateOnly(map.EditPlot(location));
    }
}

// Linux XP2 RVA 0x2bd3900
void Instance::Update(GameCore::PlotCoord location) {
    if (location.IsValid()) Update(GameCore::Map::EditInstance().EditPlot(location));
}

// Linux XP2 RVA 0x2bd3930
void Instance::UpdateAndTestAdjacent(
    GameCore::Map::Plot::Instance* plot,
    std::function<bool(const GameCore::Map::Plot::Instance*)> test) {
    if (!plot) return;
    const auto center = plot->GetLocation();
    auto& map = GameCore::Map::EditInstance();
    for (int direction = 0; direction < 6; ++direction) {
        const auto location = map.GetAdjacentPlotLocation(center, static_cast<GameCore::DirectionTypes>(direction));
        if (!location.IsValid()) continue;
        auto* adjacent = map.EditPlot(location);
        if (!adjacent) continue;
        UpdateOnly(adjacent);
        if (test(adjacent)) UpdateOnly(adjacent);
    }
}

} // namespace GameCore::Rules::Appeal
