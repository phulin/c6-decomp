#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "FixedPointT.inl"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/BuildingReference.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DistrictReference.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Hexspace/Direction.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd4320
void GameCore::Rules::Cities::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd40e0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xd65a8912) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bd4100
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd65a8912; }

// Linux XP2 RVA 0x2bd7c30
uint Instance::GetID() const { return 0xd65a8912; }

} // namespace GameCore::Rules::Cities

// Linux XP2 RVA 0x2bd4190
void GameCore::Rules::Cities::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Cities {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd4050
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Cities.cpp",
            59, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd40d0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd4110
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd4180
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd41a0
void Instance::Initialize() {
    m_uiLastReadVersion = 0;
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2bd4330
void Instance::Uninitialize() {
    UnsubscribeFromSignals();
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd4360
void Instance::UnsubscribeFromSignals() {
    m_plotCityOwnershipChanged.Unsubscribe();
    m_plotSubmergedStateChanged.Unsubscribe();
}

// Linux XP2 RVA 0x2bd41b0
void Instance::SubscribeToSignals() {
    m_plotCityOwnershipChanged = GameCore::Game::GetInstance().GetSignals().OnPlotCityOwnershipChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlotCityOwnershipChanged));
    m_plotSubmergedStateChanged = GameCore::Game::GetInstance().GetSignals().OnPlotSubmergedStateChanged.Subscribe(
        GameCore::Message::Slot(this, &Instance::OnPlotSubmergedStateChanged));
}

// Linux XP2 RVA 0x2bd4380
void Instance::OnConstructionChanged(GameCore::BuildingTypes eBuilding,
                                     GameCore::PlotCoord kBuildingLocation,
                                     GameCore::City::Instance* pkCity,
                                     int iProgress,
                                     bool bFirstAdd) {
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    (void)kPlayerManager.GetPlayer(pkCity->GetOwner());
    auto& kMap = GameCore::Map::EditInstance();
    (void)kMap.EditPlot(kBuildingLocation);
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition) return;
    const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinition->GetBuildingTypeHash());
    if (!buildingDefXp2 || !buildingDefXp2->IsBlocksCoastalFlooding()) return;

    GameCore::Player::CityID kCityID = pkCity->GetComponentID();
    auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2bd7250
    const auto updateFloodMitigation = [&kCoastalLowlands, kCityID, eBuilding,
                                        kBuildingLocation, iProgress, bFirstAdd](GameCore::PlotCoord kLocation) {
        const auto& kMap = GameCore::Map::GetInstance();
        const int iPlotIndex = kMap.GetPlotIndex(kLocation);
        if (kCoastalLowlands.IsSubmerged(iPlotIndex)) return;
        const GameCore::Reporting::Event::Type kType(
            bFirstAdd ? 0x731d8604 : 0x61f2c9bf, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kCityID);
        const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eBuilding));
        const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        const GameCore::Reporting::Value progress(0x55762793, iProgress);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location, progress);
    };
    kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, updateFloodMitigation);
}

// Linux XP2 RVA 0x2bd4580
void Instance::OnConstructionComplete(GameCore::BuildingTypes eBuilding,
                                      GameCore::PlotCoord kBuildingLocation,
                                      GameCore::City::Instance* pkCity,
                                      bool bFromTransfer) {
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    auto& kPlayer = kPlayerManager.GetPlayer(pkCity->GetOwner());
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition) return;

    const int iBuildingPlotIndex = pkCity->GetBuildings().GetBuildingLocation(eBuilding);
    if (iBuildingPlotIndex >= 0) {
        const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinition->GetTypeHash());
        if (buildingDefXp2 && buildingDefXp2->IsNuclearReactor()) {
            GameCore::Game::Fallout::Manager::GetInstance().AddNuclearReactor(
                iBuildingPlotIndex, pkCity->GetOwner());
        }
    }

    bool bOwnedTiles = false;
    if (kPlayer.GetCulture().IsCultureBombTrigger(eBuilding, &bOwnedTiles))
        GameCore::Rules::Economic::Get().DoCultureBombAt(kBuildingLocation, bOwnedTiles);

    auto& kMap = GameCore::Map::EditInstance();
    auto* pkBuildingPlot = kMap.EditPlot(kBuildingLocation);
    const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinition->GetBuildingTypeHash());
    if (buildingDefXp2 && buildingDefXp2->IsBlocksCoastalFlooding()) {
        GameCore::Map::Terrain::Manager::Edit().ClearCoastalFlooding(pkCity);
        GameCore::Player::CityID kCityID = pkCity->GetComponentID();
        auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
        // Linux XP2 RVA 0x2bd7510
        const auto addFloodMitigation = [&kCoastalLowlands, kCityID, eBuilding,
                                         kBuildingLocation](GameCore::PlotCoord kLocation) {
            const auto& kMap = GameCore::Map::GetInstance();
            const int iPlotIndex = kMap.GetPlotIndex(kLocation);
            if (kCoastalLowlands.IsSubmerged(iPlotIndex)) return;
            kCoastalLowlands.SetProtected(iPlotIndex, true);
            const GameCore::Reporting::Event::Type kType(0x731d8604, 0x28a6f43a);
            const GameCore::Reporting::Value city(0x23739f42, kCityID);
            const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eBuilding));
            const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
            const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
            const GameCore::Reporting::Value progress(0x55762793, 100);
            GameCore::Reporting::Event::Send(kType, city, building, construction, location, progress);
        };
        kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, addFloodMitigation);
    }
    if (!buildingDefXp2) return;
    if (buildingDefXp2->IsBridge())
        pkBuildingPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(4), true);
    if (buildingDefXp2->IsCanalWonder()) {
        pkBuildingPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
        const auto eCanalDistrict = pkBuildingPlot->GetDistrictType();
        const auto* pkCanalDef = GameCore::Definitions::GetDistrictDefinitions().Find(
            static_cast<std::uint32_t>(eCanalDistrict));
        if (pkCanalDef) {
            for (int iI = 0; iI < 6; ++iI) {
                auto* pkAdjacentPlot = kMap.EditAdjacentPlot(pkBuildingPlot->GetX(), pkBuildingPlot->GetY(),
                    static_cast<GameCore::DirectionTypes>(iI));
                if (!pkAdjacentPlot || pkAdjacentPlot->GetCityAttributes().GetDistrictType() != eCanalDistrict ||
                    pkAdjacentPlot->GetCityAttributes().IsDistrictComplete()) continue;
                const GameCore::PlotCoord kAdjacentLocation = pkAdjacentPlot->GetLocation();
                pkCity->EditBuildQueue().PostCreateDistrict(*pkCanalDef, kAdjacentLocation, false);
            }
        }
    }
    if (buildingDefinition->IsIsWonder())
        WonderConstructionComplete(eBuilding, kBuildingLocation, pkCity, bFromTransfer);
}

// Linux XP2 RVA 0x2bd51a0
void Instance::OnBuildingRemoved(GameCore::BuildingTypes eBuilding,
                                 GameCore::PlotCoord kBuildingLocation,
                                 GameCore::City::Instance* pkCity,
                                 bool bWasCompleted) {
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!pkCity || !buildingDefinition) return;
    const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        buildingDefinition->GetBuildingTypeHash());
    if (!buildingDefXp2 || !buildingDefXp2->IsBlocksCoastalFlooding()) return;

    GameCore::Player::CityID kCityID = pkCity->GetComponentID();
    auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2bd77e0
    const auto removeFloodMitigation = [&kCoastalLowlands, kCityID, eBuilding,
                                        kBuildingLocation](GameCore::PlotCoord kLocation) {
        const auto& kMap = GameCore::Map::GetInstance();
        const int iPlotIndex = kMap.GetPlotIndex(kLocation);
        if (kCoastalLowlands.IsProtected(iPlotIndex)) kCoastalLowlands.SetProtected(iPlotIndex, false);
        if (GameCore::Context::Globals::IsShuttingDown()) return;
        const GameCore::Reporting::Event::Type kType(0x7c6d0e38, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kCityID);
        const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eBuilding));
        const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location);
    };
    kCoastalLowlands.EnumerateCityCoastalLowlands(kCityID, removeFloodMitigation);
    (void)bWasCompleted;
}

// Linux XP2 RVA 0x2bd5360
void Instance::OnPlotCityOwnershipChanged(const GameCore::PlotCoord& kLocation,
                                          const GameCore::Player::CityID kNewOwner,
                                          const GameCore::Player::CityID kPrevOwner) {
    if (!kNewOwner.IsValid()) return;
    const auto* pkCity = GameCore::City::CManager::GetCity(kNewOwner);
    if (!pkCity) return;
    auto& kCoastalLowlands = GameCore::Map::Terrain::Manager::Edit().EditCoastalLowlands();
    GameCore::PlotCoord kProtectingBuildingLocation;
    const int iPlotIndex = GameCore::Map::GetInstance().GetPlotIndex(kLocation);
    if (iPlotIndex < 0) return;
    if (kCoastalLowlands.IsProtected(iPlotIndex)) {
        const GameCore::Reporting::Event::Type kType(0x7c6d0e38, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kPrevOwner);
        const GameCore::Reporting::Value building(0x1f17221, -1);
        const GameCore::Reporting::Value location(0x8c468e3c, kLocation);
        const GameCore::Reporting::Value lowland(0xfb41beaa, kLocation);
        GameCore::Reporting::Event::Send(kType, city, building, location, lowland);
    }
    if (kCoastalLowlands.IsSubmerged(iPlotIndex)) {
        kCoastalLowlands.SetProtected(iPlotIndex, false);
        return;
    }

    GameCore::BuildingTypes eProtectingBuilding = static_cast<GameCore::BuildingTypes>(-1);
    if (!kCoastalLowlands.HasFloodProtectionAt(
            kNewOwner, kLocation, &eProtectingBuilding, nullptr)) {
        kCoastalLowlands.SetProtected(iPlotIndex, false);
        return;
    }
    kCoastalLowlands.SetFlooded(iPlotIndex, false);
    kCoastalLowlands.SetProtected(iPlotIndex, true);
    const auto& kMap = GameCore::Map::GetInstance();
    const int iBuildingPlotIndex = pkCity->GetBuildings().GetBuildingLocation(eProtectingBuilding);
    {
        GameCore::PlotCoord kProtectingBuildingLocation;
        kProtectingBuildingLocation = kMap.GetPlotXY(iBuildingPlotIndex);
        const GameCore::Reporting::Event::Type kType(0x731d8604, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kNewOwner);
        const GameCore::Reporting::Value building(0x1f17221, static_cast<int>(eProtectingBuilding));
        const GameCore::Reporting::Value construction(0x8c468e3c, kProtectingBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        const GameCore::Reporting::Value progress(0x55762793, 100);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location, progress);
    }
}

// Linux XP2 RVA 0x2bd68e0
void Instance::OnPlotSubmergedStateChanged(const GameCore::PlotCoord& kLocation, bool) {
    if (GameCore::Context::Globals::IsShuttingDown()) return;
    auto& kMap = GameCore::Map::EditInstance();
    auto* pkPlot = kMap.EditPlot(kLocation);
    if (!pkPlot) return;
    const GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
    auto* pkCity = GameCore::City::CManager::EditCity(kCityID);
    if (!pkCity) return;
    const auto& kCityBuildQueue = pkCity->GetBuildQueue();
    const auto& kBuildingDefs = GameCore::Definitions::GetBuildingDefinitions();
    const int iBuildingDefCount = static_cast<int>(kBuildingDefs.size());
    for (int eBuilding = 0; eBuilding < iBuildingDefCount; ++eBuilding) {
        const GameCore::HashID hash(eBuilding);
        const int iBuildingPlotIndex = kCityBuildQueue.GetConstructionPlot(hash);
        if (iBuildingPlotIndex < 0) continue;
        const auto* buildingDefinition = kBuildingDefs.At(static_cast<std::uint32_t>(eBuilding));
        if (!buildingDefinition) continue;
        const auto* buildingDefXp2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
            buildingDefinition->GetBuildingTypeHash());
        if (!buildingDefXp2 || !buildingDefXp2->IsBlocksCoastalFlooding()) continue;
        const GameCore::PlotCoord kBuildingLocation = kMap.GetPlotXY(iBuildingPlotIndex);
        const GameCore::Reporting::Event::Type kType(0x7c6d0e38, 0x28a6f43a);
        const GameCore::Reporting::Value city(0x23739f42, kCityID);
        const GameCore::Reporting::Value building(0x1f17221, eBuilding);
        const GameCore::Reporting::Value construction(0x8c468e3c, kBuildingLocation);
        const GameCore::Reporting::Value location(0xfb41beaa, kLocation);
        GameCore::Reporting::Event::Send(kType, city, building, construction, location);
    }
}

// Linux XP2 RVA 0x2bd5680
void Instance::EnumerateCityMinimumDistancePlots(
    const GameCore::City::Instance* pkCity,
    std::function<void(const GameCore::City::Instance*, const GameCore::Map::Plot::Instance*)> FUNC) {
    if (!pkCity) return;

    int iRange = GameCore::Context::Globals::GetParameters()->CITY_MIN_RANGE();
    GameCore::PlotCoord kCityLocation = pkCity->GetLocation();
    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance* pkCityPlot = kMap.GetPlot(kCityLocation);
    const GameCore::Map::Landmass::Instance* pkCityLandmass = pkCityPlot->GetLandmass();
    if (!pkCityPlot) return;

    for (int iDX = -iRange; iDX <= iRange; ++iDX) {
        for (int iDY = -iRange; iDY <= iRange; ++iDY) {
            const auto* pkLoopPlot = kMap.GetPlotFromDeltaWithRangeCheck(kCityLocation, iDX, iDY, iRange);
            if (!pkLoopPlot) continue;
            if (pkLoopPlot->GetLandmass() != pkCityLandmass &&
                kMap.GetPlotDistance(pkLoopPlot->GetLocation(), kCityLocation) >= iRange)
                continue;
            FUNC(pkCity, pkLoopPlot);
        }
    }
}

// Linux XP2 RVA 0x2bd57d0
GameCore::Player::CityID Instance::FindCityWithinMinimumDistanceToCity(
    const GameCore::Map::Plot::Instance* pkPlot) {
    int iRange = GameCore::Context::Globals::GetParameters()->CITY_MIN_RANGE();
    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    GameCore::PlotCoord kLocation = pkPlot->GetLocation();
    const GameCore::Map::Landmass::Instance* pkLandmass = pkPlot->GetLandmass();

    for (int iDX = -iRange; iDX <= iRange; ++iDX) {
        for (int iDY = -iRange; iDY <= iRange; ++iDY) {
            const auto* pkLoopPlot = kMap.GetPlotFromDeltaWithRangeCheck(kLocation, iDX, iDY, iRange);
            if (pkLoopPlot) {
                if (pkLoopPlot->IsCity()) {
                    if (pkLoopPlot->GetLandmass() == pkLandmass) {
                        return pkLoopPlot->GetCityAttributes().GetOwningCity();
                    } else if (kMap.GetPlotDistance(pkLoopPlot->GetLocation(), kLocation) < iRange) {
                        return pkLoopPlot->GetCityAttributes().GetOwningCity();
                    }
                }
            }
        }
    }
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2bd64d0
GameCore::DistrictTypes Instance::GetCanalDistrict() {
    const auto& districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
    for (const auto* kDistrictXP2 : districtsXP2) {
        if (!kDistrictXP2->IsCanal()) continue;
        const auto* pkDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
            kDistrictXP2->GetDistrictTypeHash());
        if (pkDistrict) return static_cast<GameCore::DistrictTypes>(pkDistrict->GetCollectionIndex());
    }
    return static_cast<GameCore::DistrictTypes>(-1);
}

// Linux XP2 RVA 0x2bd6560
void Instance::MarkAdjacentCitiesNavigable(GameCore::Map::Plot::Instance* pkPlot) {
    GameCore::Map::Instance* pkMap = GameCore::Context::Globals::EditMap();
    for (int dir = 0; dir < 6; ++dir) {
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        auto* neighbor = pkMap->EditAdjacentPlot(kLocation, static_cast<GameCore::DirectionTypes>(dir));
        if (!neighbor || !neighbor->IsCity()) continue;
        if (!neighbor->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
            neighbor->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
    }
}

// Linux XP2 RVA 0x2bd6610
bool Instance::IsAdjacentToCanalWonder(GameCore::PlotCoord kLocation, bool bWonderComplete) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    const auto& buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
    GameCore::BuildingTypes eCanalWonder = static_cast<GameCore::BuildingTypes>(-1);
    for (const auto& kBuilding : buildings) {
        const auto* pkBuildingInfo = buildings.Find(kBuilding->GetBuildingTypeHash());
        const auto* pkXP2BuildingInfo = buildingsXP2.Find(pkBuildingInfo->GetBuildingTypeHash());
        if (pkXP2BuildingInfo && pkXP2BuildingInfo->IsCanalWonder())
            eCanalWonder = static_cast<GameCore::BuildingTypes>(kBuilding->GetCollectionIndex());
    }
    if (eCanalWonder == static_cast<GameCore::BuildingTypes>(-1)) return false;

    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
            kLocation, static_cast<GameCore::DirectionTypes>(iI));
        if (!pkAdjacentPlot || pkAdjacentPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1))
            continue;
        if (pkAdjacentPlot->GetCityAttributes().GetWonderType() == eCanalWonder)
            return pkAdjacentPlot->GetCityAttributes().IsWonderComplete() == bWonderComplete;
    }
    return false;
}

// Linux XP2 RVA 0x2bd5920
bool Instance::CanHaveDistrict(const GameCore::Map::Plot::Instance* pkPlot,
                               GameCore::DistrictTypes eType,
                               GameCore::PlayerTypes ePlayer,
                               GameCore::IDType cityID) {
    if (!pkPlot) return false;
    const auto& kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    if (!kPlayerManager.IsValid(ePlayer)) return false;
    const auto& kPlayer = kPlayerManager.GetPlayer(ePlayer);
    const auto* pkCity = kPlayer.GetCities().Find(cityID);
    if (!pkCity) return false;
    const auto& kTerrainBuilder = kMap.GetTerrainBuilder();
    const bool modifiedValidFeature = pkCity->GetBuildQueue().GetValidFeatureForDistrict(
        eType, pkPlot->GetFeatureType());
    const bool canAutomaticallyRemoveFeature =
        kTerrainBuilder.CanCityRemoveFeature(pkPlot, *pkCity, true);
    const bool canAutomaticallyHarvestResource =
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, *pkCity, true);
    return kMap.GetImprovementBuilder().CanHaveDistrict(
        pkPlot, eType, ePlayer, true, canAutomaticallyRemoveFeature,
        canAutomaticallyHarvestResource, modifiedValidFeature, pkCity);
}

// Linux XP2 RVA 0x2bd5a70
bool Instance::CanHaveWonder(const GameCore::Map::Plot::Instance* pkPlot,
                             GameCore::BuildingTypes eWonder,
                             GameCore::PlayerTypes ePlayer,
                             GameCore::IDType cityID) {
    if (!pkPlot) return false;
    const auto& kMap = GameCore::Map::GetInstance();
    if (!pkPlot->IsFinalKindOf(0)) pkPlot = kMap.GetPlot(pkPlot->GetLocation());
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    if (!kPlayerManager.IsValid(ePlayer)) return false;
    const auto& kPlayer = kPlayerManager.GetPlayer(ePlayer);
    const auto* pkCity = kPlayer.GetCities().Find(cityID);
    if (!pkCity) return false;
    const auto& kTerrainBuilder = kMap.GetTerrainBuilder();
    const bool modifiedValidFeature =
        pkCity->GetBuildQueue().GetValidFeatureForWonder(pkPlot->GetFeatureType());
    const bool canAutomaticallyRemoveFeature =
        kTerrainBuilder.CanCityRemoveFeature(pkPlot, *pkCity, true);
    const bool canAutomaticallyHarvestResource =
        GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(pkPlot, *pkCity, true);
    return kMap.GetImprovementBuilder().CanHaveWonder(
        pkPlot, eWonder, ePlayer, true, canAutomaticallyRemoveFeature,
        canAutomaticallyHarvestResource, false, modifiedValidFeature, pkCity);
}

// Linux XP2 RVA 0x2bd5bc0
bool Instance::CanHaveCanal(const GameCore::Map::Plot::Instance* pkPlot,
                            const GameCore::Map::Plot::Instance* pkAssumedWater,
                            bool bIgnoreDistrictCheck) {
    const auto& kMap = GameCore::Map::GetInstance();
    const auto& kImprovementBuilder = kMap.GetImprovementBuilder();
    const auto& kTerrainBuilder = kMap.GetTerrainBuilder();
    GameCore::DistrictTypes eCanalDistrict = GetCanalDistrict();
    const GameCore::Definition::DistrictReference pkDistrictDefinition =
        GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(eCanalDistrict));
    if (!pkPlot || !pkDistrictDefinition || pkPlot->IsWater() || pkPlot->IsMountain() || pkPlot->IsHills())
        return false;

    const GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
    const auto* pkCity = GameCore::City::CManager::GetCity(kCityID);
    if (!pkCity) return false;
    if (!bIgnoreDistrictCheck && pkPlot->GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1))
        return false;

    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(iI));
        if (pkAdjacentPlot && pkAdjacentPlot->GetDistrictType() != static_cast<GameCore::DistrictTypes>(-1) &&
            pkAdjacentPlot->GetDistrictType() == eCanalDistrict)
            return false;
    }

    bool canAutomaticallyRemoveFeature = true;
    if (pkPlot->GetFeatureType() != static_cast<GameCore::FeatureTypes>(-1)) {
        canAutomaticallyRemoveFeature = kTerrainBuilder.CanCityRemoveFeature(pkPlot, *pkCity, false);
        if (!canAutomaticallyRemoveFeature) {
            const auto* pFeature = GameCore::Definitions::GetFeatureDefinitions().Find(
                static_cast<std::uint32_t>(pkPlot->GetFeatureType()));
            const auto* pXP2FeatureInfo = pFeature
                ? GameCore::Definitions::GetFeature_XP2Definitions().Find(pFeature->GetFeatureTypeHash())
                : nullptr;
            canAutomaticallyRemoveFeature = pXP2FeatureInfo && pXP2FeatureInfo->IsValidDistrictPlacement();
        }
    }

    bool canAutomaticallyHarvestResource = false;
    const auto owner = pkPlot->GetOwner();
    const auto resource = pkPlot->GetResourceType();
    if (GameCore::Map::Resource::Manager::GetVisibleResource(owner, resource) !=
        static_cast<GameCore::ResourceTypes>(-1)) {
        canAutomaticallyHarvestResource = GameCore::Map::Resource::Manager::CanCityAutoHarvestResource(
            pkPlot, *pkCity, false);
        if (!canAutomaticallyRemoveFeature || !canAutomaticallyHarvestResource) return false;
    } else if (!canAutomaticallyRemoveFeature) {
        return false;
    }

    int iLandSeaFlips = 0;
    bool bLastTileWater = false;
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(iI));
        bool bCurrentTileWater = bLastTileWater;
        if (pkAdjacentPlot) {
            GameCore::DistrictTypes eDistrictInPlot = pkAdjacentPlot->GetDistrictType();
            if (eDistrictInPlot != static_cast<GameCore::DistrictTypes>(-1) &&
                pkAdjacentPlot->GetOwner() != static_cast<GameCore::PlayerTypes>(-1)) {
                const auto* pkAdjacentCity = GameCore::City::CManager::GetCity(
                    pkAdjacentPlot->GetCityAttributes().GetOwningCity());
                if (pkAdjacentCity) {
                    const auto* pkDistrict = pkAdjacentCity->GetDistricts().GetDistrictAt(
                        pkAdjacentPlot->GetLocation());
                    if (pkDistrict && pkDistrict->IsComplete() && eDistrictInPlot == eCanalDistrict)
                        return false;
                }
            }
            bCurrentTileWater = pkAdjacentPlot->IsCity() || pkAdjacentPlot->IsShallowWater();
            if (!bCurrentTileWater && pkAssumedWater)
                bCurrentTileWater = pkAdjacentPlot->GetIndex() == pkAssumedWater->GetIndex();
        }
        if (iI != 0 && bCurrentTileWater != bLastTileWater) ++iLandSeaFlips;
        bLastTileWater = bCurrentTileWater;
    }
    return iLandSeaFlips >= 3 && iLandSeaFlips <= 4;
}

// Linux XP2 RVA 0x2bd5f10
GameCore::DirectionTypes Instance::GetCanalWonderDirection(const GameCore::Map::Plot::Instance* pkPlot) {
    const auto eOwner = pkPlot->GetOwner();
    if (eOwner == static_cast<GameCore::PlayerTypes>(-1)) return static_cast<GameCore::DirectionTypes>(-1);
    GameCore::DistrictTypes eCanalDistrict = GetCanalDistrict();
    const GameCore::Definition::DistrictReference pkDistrictDefinition =
        GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(eCanalDistrict));
    if (!pkDistrictDefinition || pkPlot->IsWater() || pkPlot->IsHills())
        return static_cast<GameCore::DirectionTypes>(-1);

    const auto& kMap = GameCore::Map::GetInstance();
    for (int iI = 0; iI < 6; ++iI) {
        const auto* pkAdjacentPlot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(iI));
        if (!pkAdjacentPlot) continue;
        const GameCore::DistrictTypes eAdjacentDistrict = pkAdjacentPlot->GetDistrictType();
        if (eAdjacentDistrict == static_cast<GameCore::DistrictTypes>(-1) ||
            pkAdjacentPlot->GetOwner() == static_cast<GameCore::PlayerTypes>(-1)) continue;
        const auto* pkAdjacentCity = GameCore::City::CManager::GetCity(
            pkAdjacentPlot->GetCityAttributes().GetOwningCity());
        if (pkAdjacentCity && eAdjacentDistrict == eCanalDistrict &&
            pkAdjacentCity->GetDistricts().GetDistrictAt(pkAdjacentPlot->GetLocation()))
            return static_cast<GameCore::DirectionTypes>(-1);
    }

    for (int d = 0; d < 3; ++d) {
        const auto* a = kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d));
        if (!a) continue;
        if (!a->IsShallowWater() && (a->GetOwner() != eOwner ||
            (!a->IsCity() && !CanHaveCanal(a, pkPlot, false)))) continue;
        const auto* b = kMap.GetAdjacentPlot(pkPlot->GetLocation(), static_cast<GameCore::DirectionTypes>(d + 3));
        if (!b) continue;
        if (!b->IsShallowWater() && (b->GetOwner() != eOwner ||
            (!b->IsCity() && !CanHaveCanal(b, pkPlot, false)))) continue;
        if ((a->IsCity() || a->IsShallowWater()) &&
            (b->IsCity() || b->IsShallowWater())) continue;

        const auto* d1Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 1) % 6));
        const auto* d2Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 2) % 6));
        if (d1Plot && d2Plot &&
            (d1Plot->IsShallowWater() || d1Plot->IsCity()) &&
            (d2Plot->IsShallowWater() || d2Plot->IsCity())) continue;
        const auto* d4Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 4) % 6));
        const auto* d5Plot = kMap.GetAdjacentPlot(pkPlot->GetLocation(),
            static_cast<GameCore::DirectionTypes>((d + 5) % 6));
        if (d4Plot && d5Plot &&
            (d4Plot->IsShallowWater() || d4Plot->IsCity()) &&
            (d5Plot->IsShallowWater() || d5Plot->IsCity())) continue;

        if (a->IsShallowWater() || b->IsShallowWater())
            return static_cast<GameCore::DirectionTypes>(d);
        if (a->IsCity() && a->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
            return static_cast<GameCore::DirectionTypes>(d);
        if (b->IsCity() && b->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
            return static_cast<GameCore::DirectionTypes>(d);

        bool haveWaterSource = false;
        for (int i = 0; i < 3 && !haveWaterSource; ++i) {
            const auto* p = kMap.GetAdjacentPlot(a->GetLocation(),
                static_cast<GameCore::DirectionTypes>((d + 5 + i) % 6));
            if (p && p->IsShallowWater()) {
                haveWaterSource = true;
            } else if (p && p->IsCity() &&
                       p->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1))) {
                haveWaterSource = true;
            }
        }
        if (haveWaterSource) return static_cast<GameCore::DirectionTypes>(d);

        for (int i = 0; i < 3; ++i) {
            const auto* p = kMap.GetAdjacentPlot(b->GetLocation(),
                static_cast<GameCore::DirectionTypes>((d + 2 + i) % 6));
            if (p && p->IsShallowWater()) return static_cast<GameCore::DirectionTypes>(d);
            if (p && p->IsCity() &&
                p->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1)))
                return static_cast<GameCore::DirectionTypes>(d);
        }
    }
    return static_cast<GameCore::DirectionTypes>(-1);
}

// Linux XP2 RVA 0x2bd49e0
void Instance::OnPostConstructionComplete(GameCore::BuildingTypes eBuilding,
                                          GameCore::PlotCoord kBuildingLocation,
                                          GameCore::City::Instance* pkCity,
                                          bool bFromTransfer) {
    auto& kPlayerManager = GameCore::Player::Manager::GetInstance();
    (void)kPlayerManager.GetPlayer(pkCity->GetOwner());
    const GameCore::Definition::BuildingReference buildingDefinition =
        GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || !buildingDefinition->IsIsWonder()) return;
    PostWonderConstructionComplete(eBuilding, kBuildingLocation, pkCity, bFromTransfer);
}

// Linux XP2 RVA 0x2bd5110
void Instance::PostWonderConstructionComplete(GameCore::BuildingTypes eBuilding,
                                              GameCore::PlotCoord,
                                              GameCore::City::Instance* pkCity,
                                              bool bFromTransfer) {
    const auto* buildingDefinition = GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || bFromTransfer || !buildingDefinition->IsIsWonder() || !pkCity) return;
    if (pkCity->GetWonderGrantEnvoys() <= 0) return;
    auto& player = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
    player.EditInfluence().ChangeTokensToGive(pkCity->GetWonderGrantEnvoys());
}

// Linux XP2 RVA 0x2bd4de0
void Instance::WonderConstructionComplete(GameCore::BuildingTypes eBuilding,
                                          GameCore::PlotCoord kLocation,
                                          GameCore::City::Instance* pkCity,
                                          bool bFromTransfer) {
    const GameCore::Definition::BuildingReference buildingDefinition =
        GameCore::Definitions::GetBuildingDefinitions().At(
        static_cast<std::uint32_t>(eBuilding));
    if (!buildingDefinition || bFromTransfer || !buildingDefinition->IsIsWonder()) return;

    auto& kCityPlayer = GameCore::Player::Manager::GetInstance().GetPlayer(pkCity->GetOwner());
    const auto& kGameConfig = *GameCore::Context::Globals::GetConfiguration();
    for (auto* pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (!pkPlayer->IsHuman()) continue;
        if (kGameConfig.IsAnyMultiplayer()) {
            if (pkPlayer->GetID() == kCityPlayer.GetID()) {
                Localization::String szMessage;
                Localization::String szSummary;
                {
                    const Localization::String text =
                        Localization::Lookup("LOC_NOTIFICATION_WONDER_COMPLETED_MESSAGE");
                    szMessage = text;
                }
                {
                    const Localization::String text = Localization::Lookup(
                        "LOC_NOTIFICATION_WONDER_COMPLETED_HOTSEAT_CURRENT_PLAYER_SUMMARY");
                    szSummary = text;
                }
                szSummary << buildingDefinition->GetName();
                const GameCore::PlayerTypes eToPlayer = pkPlayer->GetID();
                GameCore::Reporting::Notification::Type kType(0x7cacc6ff);
                GameCore::Reporting::Notification::Send(
                    eToPlayer, kType, kLocation, szMessage, szSummary);
            } else if (pkPlayer->GetDiplomacy().HasMet(kCityPlayer.GetID())) {
                SendWonderCompletedByMetPlayerNotification(
                    *pkPlayer, kCityPlayer, *buildingDefinition, kLocation);
            } else {
                SendWonderCompletedByUnmetPlayerNotification(*pkPlayer, *buildingDefinition);
            }
        } else if (pkPlayer->GetID() != pkCity->GetOwner()) {
            if (pkPlayer->GetDiplomacy().HasMet(pkCity->GetOwner()))
                SendWonderCompletedByMetPlayerNotification(
                    *pkPlayer, kCityPlayer, *buildingDefinition, kLocation);
            else
                SendWonderCompletedByUnmetPlayerNotification(*pkPlayer, *buildingDefinition);
        }
    }
    RemoveWonderFromCities(eBuilding, pkCity->GetComponentID());
}

// Linux XP2 RVA 0x2bd6b30
void Instance::RemoveWonderFromCities(
    GameCore::BuildingTypes eWonderBuilding,
    const GameCore::Player::CityID& kWonderCompleteCity) {
    auto* pkMap = GameCore::Context::Globals::EditMap();
    auto& kPlayerManager = GameCore::Context::Globals::GetPlayerManager();
    for (auto* pkPlayer : kPlayerManager.GetAlive()) {
        auto& kCities = pkPlayer->EditCities();
        auto itrCity = kCities.Begin();
        while (itrCity != kCities.End()) {
            int iPlotIndex = itrCity->GetBuildQueue().GetConstructionPlot(eWonderBuilding);
            bool bQueueChanged;
            if (iPlotIndex < 0) {
                auto& kBuildQueue = itrCity->EditBuildQueue();
                bQueueChanged = kBuildQueue.RemoveBuilding(eWonderBuilding);
            } else {
                GameCore::PlotCoord kLocation = pkMap->GetPlot(iPlotIndex)->GetLocation();
                GameCore::FixedPoint xProductionSalvage(0);
                if (itrCity->GetComponentID() != kWonderCompleteCity) {
                    const GameCore::FixedPoint xHalfProduction(50);
                    const GameCore::FixedPoint xProgress(
                        itrCity->GetBuildQueue().GetProgress(eWonderBuilding));
                    xProductionSalvage = xProgress * xHalfProduction / GameCore::FixedPoint(100);
                    if (xProductionSalvage > GameCore::FixedPoint(0))
                        pkPlayer->EditStats().AddWonderLostPlot(iPlotIndex);
                }

                bQueueChanged = itrCity->EditBuildQueue().RemoveBuilding(eWonderBuilding);
                const auto* pkBuilding = GameCore::Definitions::GetBuildingDefinitions().Find(
                    static_cast<std::uint32_t>(eWonderBuilding));
                const auto* pkBuildingXP2 = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
                    pkBuilding->GetBuildingTypeHash());
                if (pkBuildingXP2 && pkBuildingXP2->IsCanalWonder()) {
                    GameCore::DistrictTypes eCanalDistrict =
                        GameCore::Rules::Cities::Get().GetCanalDistrict();
                    const auto* pkCanalDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
                        static_cast<std::uint32_t>(eCanalDistrict));
                    if (pkCanalDistrict) {
                        for (int iDirection = 0; iDirection < 6; ++iDirection) {
                            auto* pkAdjacentPlot = pkMap->EditAdjacentPlot(
                                kLocation, static_cast<GameCore::DirectionTypes>(iDirection));
                            if (!pkAdjacentPlot ||
                                pkAdjacentPlot->GetCityAttributes().GetDistrictType() != eCanalDistrict ||
                                pkAdjacentPlot->GetCityAttributes().IsDistrictComplete())
                                continue;
                            const GameCore::PlotCoord kAdjacentLocation = pkAdjacentPlot->GetLocation();
                            auto* pkDistrict = itrCity->EditDistricts().EditDistrictAt(kAdjacentLocation);
                            if (pkDistrict && !pkDistrict->IsComplete())
                                itrCity->EditDistricts().RemoveDistrict(pkDistrict);
                        }
                    }
                }

                if (xProductionSalvage > GameCore::FixedPoint(0)) {
                    itrCity->EditBuildQueue().AddSalvageProgress(xProductionSalvage);
                    Localization::String szMessage;
                    Localization::String szSummary;
                    const auto* pkBuildingDefinition =
                        GameCore::Definitions::GetBuildingDefinitions().At(
                            static_cast<std::uint32_t>(eWonderBuilding));
                    {
                        const Localization::String text =
                            Localization::Lookup("LOC_NOTIFICATION_WONDER_FAILED_MESSAGE");
                        szMessage = text;
                    }
                    {
                        const Localization::String text =
                            Localization::Lookup("LOC_NOTIFICATION_WONDER_FAILED_SUMMARY");
                        szSummary = text;
                    }
                    szSummary << pkBuildingDefinition->GetName();
                    szSummary << xProductionSalvage.AsInt();
                    szSummary << itrCity->GetName();
                    GameCore::Reporting::Notification::Send(
                        pkPlayer->GetID(), GameCore::Reporting::Notification::Type(0x068a4372),
                        itrCity->GetLocation(), szMessage, szSummary);
                }
            }
            if (bQueueChanged) itrCity->EditBuildQueue().CheckActiveProduction();
            ++itrCity;
        }
    }
}

// Linux XP2 RVA 0x2bd6740
bool Instance::OnPreCreateWonder(GameCore::BuildingTypes eWonderType,
                                 const GameCore::Map::Plot::Instance* pkWonderPlot,
                                 GameCore::City::Instance& kCity) {
    const auto* pkXP2BuildingInfo = GameCore::Definitions::GetBuilding_XP2Definitions().Find(
        GameCore::Types::GetHash(eWonderType));
    if (!pkXP2BuildingInfo || !pkXP2BuildingInfo->IsCanalWonder()) return true;
    const auto* pkCanalDef = GameCore::Definitions::GetDistrictDefinitions().At(
        static_cast<std::uint32_t>(GetCanalDistrict()));
    if (!pkCanalDef) return true;
    GameCore::DirectionTypes eCanalDirection = GetCanalWonderDirection(pkWonderPlot);
    const auto& kMap = GameCore::Map::GetInstance();
    const auto* pkAdjacentPlot = kMap.GetAdjacentPlot(pkWonderPlot->GetLocation(), eCanalDirection);
    if (pkAdjacentPlot && !pkAdjacentPlot->IsShallowWater() && !pkAdjacentPlot->IsCity()) {
        const auto kAdjacentLocation = pkAdjacentPlot->GetLocation();
        const auto kWonderLocation = pkWonderPlot->GetLocation();
        kCity.EditBuildQueue().PreCreateCanalConnection(*pkCanalDef, kAdjacentLocation, kWonderLocation);
    }
    const auto eOppositeDirection = GameCore::Map::Hexspace::Direction::TurnAround(
        static_cast<int>(eCanalDirection));
    const auto* pkOppositePlot = kMap.GetAdjacentPlot(pkWonderPlot->GetLocation(), eOppositeDirection);
    if (pkOppositePlot && !pkOppositePlot->IsShallowWater() && !pkOppositePlot->IsCity()) {
        const auto kOppositeLocation = pkOppositePlot->GetLocation();
        const auto kWonderLocation = pkWonderPlot->GetLocation();
        kCity.EditBuildQueue().PreCreateCanalConnection(*pkCanalDef, kOppositeLocation, kWonderLocation);
    }
    return true;
}

} // namespace GameCore::Rules::Cities
