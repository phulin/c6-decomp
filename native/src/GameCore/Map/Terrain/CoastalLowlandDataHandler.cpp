#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/City/CManager.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "Localization/Functions.hpp"
#include "String/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include <EASTL/set.h>

namespace GameCore::Map {

// Linux XP2 RVA 0x2df22f0
Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) : CoastalLowlandDataModel(pkParent, kParentArchive) {}

// Linux XP2 RVA 0x2df2660
GameCore::Map::Terrain::CoastalLowlandList & Terrain::CoastalLowlandDataHandler::EditList() {
    return m_aCoastalLowlands.edit();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2df1f50
const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::GetParent() const {
    return *static_cast<HandlerParentType*>(m_pkParent);
}

// Linux XP2 RVA 0x2df1f70
GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::EditParent() {
    return *static_cast<HandlerParentType*>(m_pkParent);
}

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2dee2b0
void CoastalLowlandDataHandler::AddCoastalLowland(int iPlotIndex, GameCore::CoastalLowlandTypes eLowlandType) {
    const auto iLowlandIndex = GameCore::Types::GetIndex(eLowlandType);
    bool bAdded = false;
    if (iLowlandIndex == GameCore::CoastalLowlandTypes(-1)) {
        auto& aCoastalLowlands = m_aCoastalLowlands.edit();
        auto* itr = aCoastalLowlands.begin();
        for (; itr != aCoastalLowlands.end(); ++itr) {
            if (itr->m_iPlotIndex == iPlotIndex) {
                aCoastalLowlands.erase(itr);
                if (!GameCore::Context::Globals::IsGenerating()) {
                    GameCore::Reporting::Event::Type kType(0xb3269430, 0xd1bb3ea);
                    GameCore::Reporting::Value kPlotValue(0x8c468e3c, GetParent().GetPlotXY(iPlotIndex));
                    GameCore::Reporting::Value kLowlandValue(0xb7da8da, static_cast<int>(iLowlandIndex));
                    GameCore::Reporting::Value kRemovedValue(0xbcf3a3cb, true);
                    GameCore::Reporting::Event::Send(kType, kPlotValue, kLowlandValue, kRemovedValue);
                }
                return;
            }
        }
        return;
    } else {
        CoastalLowland* pkEntry = EditCoastalLowLand(iPlotIndex);
        if (pkEntry) {
            if (pkEntry->m_eLowland == iLowlandIndex) return;
            pkEntry->m_eLowland = static_cast<GameCore::CoastalLowlandTypes>(iLowlandIndex);
        } else {
            CoastalLowland kLowlandTile;
            kLowlandTile.m_eLowland = static_cast<GameCore::CoastalLowlandTypes>(iLowlandIndex);
            kLowlandTile.m_iPlotIndex = iPlotIndex;
            const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(iPlotIndex);
            if (pkPlot) {
                kLowlandTile.m_eStartingTerrain = pkPlot->GetTerrainType();
                pkPlot->GetRiverInfo(&kLowlandTile.m_kStartingRiverInfo);
                const GameCore::PlotCoord kCoord = pkPlot->GetLocation();
                const GameCore::Map::Plot::Instance* pkWPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(4));
                const GameCore::Map::Plot::Instance* pkNWPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(5));
                const GameCore::Map::Plot::Instance* pkNEPlot = GetParent().GetAdjacentPlot(kCoord, GameCore::DirectionTypes(0));
                if (pkWPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bWOfRiver = pkWPlot->IsWOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bWOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverEFlowDirection = static_cast<char>(pkWPlot->GetRiverEFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x10;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
                if (pkNWPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bNWOfRiver = pkNWPlot->IsNWOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bNWOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverSEFlowDirection = static_cast<char>(pkNWPlot->GetRiverSEFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x20;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
                if (pkNEPlot) {
                    kLowlandTile.m_kStartingRiverInfo.m_bNEOfRiver = pkNEPlot->IsNEOfRiver();
                    if (kLowlandTile.m_kStartingRiverInfo.m_bNEOfRiver) {
                        kLowlandTile.m_kStartingRiverInfo.m_eRiverSWFlowDirection = static_cast<char>(pkNEPlot->GetRiverSWFlowDirection());
                        kLowlandTile.m_kStartingRiverInfo.m_cRiverCrossing |= 0x1;
                        ++kLowlandTile.m_kStartingRiverInfo.m_iRiverCrossingCount;
                    }
                }
            } else {
                kLowlandTile.m_eStartingTerrain = GameCore::TerrainTypes(-1);
            }
            kLowlandTile.m_bFlooded = false;
            kLowlandTile.m_bSubmerged = false;
            kLowlandTile.m_bProtected = false;
            m_aCoastalLowlands.edit().push_back(kLowlandTile);
            bAdded = true;
        }
    }
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Type kType(0xb3269430, 0xd1bb3ea);
        const GameCore::PlotCoord& kCoord = GetParent().GetPlotXY(iPlotIndex);
        GameCore::Reporting::Value kPlotValue(0x8c468e3c, kCoord);
        GameCore::Reporting::Value kLowlandValue(0xb7da8da, static_cast<int>(iLowlandIndex));
        GameCore::Reporting::Value kAddedValue(0x6e05ff7, bAdded);
        GameCore::Reporting::Event::Send(kType, kPlotValue, kLowlandValue, kAddedValue);
    }
}

// Linux XP2 RVA 0x2dee660
void CoastalLowlandDataHandler::SetFlooded(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bFlooded == bNewValue) return;
    pkTile->m_bFlooded = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Type kType(0xfc5eac6e, 0x1c8fa8d7);
        const GameCore::PlotCoord& kCoord = GetParent().GetPlotXY(iPlotIndex);
        GameCore::Reporting::Value kPlotValue(0x8c468e3c, kCoord);
        GameCore::Reporting::Value kValue(0x15808e44, bNewValue);
        const auto& kVisibility = GetParent().GetPlayerVisibility();
        const GameCore::PlayerTypes eObserver = GameCore::Context::Globals::GetLocalObserver();
        const GameCore::RevealedState eRevealed = kVisibility.GetVisibility(eObserver).GetRevealedState(iPlotIndex);
        GameCore::Reporting::Value kVisibilityValue(0xf36f4928, static_cast<int>(eRevealed));
        GameCore::Reporting::Event::Send(kType, kPlotValue, kValue, kVisibilityValue);
    }
    GameCore::Game::Climate::Manager::Edit().ChangeTilesFlooded(bNewValue ? 1 : -1);
    GameCore::Map::CityPlots& kMapCityPlots = EditParent().GetCityPlots();
    kMapCityPlots.SetValidDomains(EditParent().EditPlot(iPlotIndex));
}

// Linux XP2 RVA 0x2dee7f0
void CoastalLowlandDataHandler::SetSubmerged(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bSubmerged == bNewValue) return;
    pkTile->m_bSubmerged = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Type kType(0xfc5eac6e, 0x9fa0d089);
        const GameCore::PlotCoord& kCoord = GetParent().GetPlotXY(iPlotIndex);
        GameCore::Reporting::Value kPlotValue(0x8c468e3c, kCoord);
        GameCore::Reporting::Value kValue(0x15808e44, bNewValue);
        const auto& kVisibility = GetParent().GetPlayerVisibility();
        const GameCore::PlayerTypes eObserver = GameCore::Context::Globals::GetLocalObserver();
        const GameCore::RevealedState eRevealed = kVisibility.GetVisibility(eObserver).GetRevealedState(iPlotIndex);
        GameCore::Reporting::Value kVisibilityValue(0xf36f4928, static_cast<int>(eRevealed));
        GameCore::Reporting::Event::Send(kType, kPlotValue, kValue, kVisibilityValue);
    }
    GameCore::Game::Climate::Manager::Edit().ChangeTilesSubmerged(bNewValue ? 1 : -1);
    GameCore::Map::CityPlots& kMapCityPlots = EditParent().GetCityPlots();
    kMapCityPlots.SetValidDomains(EditParent().EditPlot(iPlotIndex));
}

// Linux XP2 RVA 0x2dee980
void CoastalLowlandDataHandler::SetProtected(int iPlotIndex, bool bNewValue) {
    CoastalLowland* pkTile = EditCoastalLowLand(iPlotIndex);
    if (!pkTile || pkTile->m_bProtected == bNewValue) return;
    pkTile->m_bProtected = bNewValue;
    if (!GameCore::Context::Globals::IsGenerating()) {
        GameCore::Reporting::Event::Type kType(0xfc5eac6e, 0xc86a06f6);
        GameCore::PlotCoord kCoord = GetParent().GetPlotXY(iPlotIndex);
        GameCore::Reporting::Value kPlotValue(0x8c468e3c, kCoord);
        GameCore::Reporting::Value kValue(0x15808e44, bNewValue);
        const auto& kVisibility = GetParent().GetPlayerVisibility();
        const GameCore::PlayerTypes eObserver = GameCore::Context::Globals::GetLocalObserver();
        const GameCore::RevealedState eRevealed = kVisibility.GetVisibility(eObserver).GetRevealedState(iPlotIndex);
        GameCore::Reporting::Value kVisibilityValue(0xf36f4928, static_cast<int>(eRevealed));
        GameCore::Reporting::Event::Send(kType, kPlotValue, kValue, kVisibilityValue);
    }
}

// Linux XP2 RVA 0x2def300
void CoastalLowlandDataHandler::FloodTile(int iPlotIndex) {
    const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(iPlotIndex);
    SetFlooded(iPlotIndex, true);
    GameCore::Game::RandomEvents& kRandEvts = GameCore::Game::RandomEvents::Edit();
    if (pkPlot->IsOwned()) {
        if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
            kRandEvts.PillageImprovement(iPlotIndex);
        } else if (pkPlot->GetCityAttributes().GetDistrictType() != GameCore::DistrictTypes(-1)) {
            kRandEvts.PillageDistrict(iPlotIndex);
        }
    }
    if (pkPlot->GetRouteType() != GameCore::RouteTypes(-1)) {
        GameCore::Map::Route::Builder& kBuilder = GameCore::Context::Globals::EditMap()->GetRouteBuilder();
        const GameCore::PlotCoord kLocation = pkPlot->GetLocation();
        kBuilder.SetRoutePillaged(kLocation, true);
    }
}

// Linux XP2 RVA 0x2deead0
void CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent) {
    struct BestPlotEntry {
        enum ScoreValues { NONE = 0, REVEALED = 1, OWNER_VISIBLE = 3 };
        int iUnused;
        int iPlotIndex;
        ScoreValues eScore;
        BestPlotEntry() : iPlotIndex(-1), eScore(NONE) {}
    };

    const GameCore::Map::Instance& kMap = GetParent();
    eastl::set<GameCore::Player::CityID> kMitigatingCities;
    eastl::vector<BestPlotEntry> aBestTargetPlots;
    GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    aBestTargetPlots.resize(kPlayerManager.GetAliveMajorsCount());
    bool bSomethingFlooded = false;
    const auto& aCoastalLowlands = m_aCoastalLowlands.get();
    for (const auto& kTile : aCoastalLowlands) {
        if (kTile.m_eLowland != eLowlandType) continue;
        const GameCore::Map::Plot::Instance* pkPlot = kMap.GetPlot(kTile.m_iPlotIndex);
        if (pkPlot->IsCity()) continue;
        GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
        if (kCityID.IsValid()) {
            if (kMitigatingCities.find(kCityID) != kMitigatingCities.end()) continue;
            if (HasFloodProtection(kCityID, nullptr, nullptr)) {
                kMitigatingCities.insert(kCityID);
                continue;
            }
        }
        FloodTile(kTile.m_iPlotIndex);
        bSomethingFlooded = true;
        const GameCore::Player::IDList& aAliveMajors = kPlayerManager.GetAliveMajorIDs();
        uint uiPlayerIndex = 0;
        for (const GameCore::PlayerTypes ePlayer : aAliveMajors) {
            BestPlotEntry& kEntry = aBestTargetPlots[uiPlayerIndex++];
            if (kEntry.eScore == BestPlotEntry::OWNER_VISIBLE) continue;
            const GameCore::RevealedState ePlotRevealedState = kMap.GetPlayerVisibility(ePlayer).GetRevealedState(kTile.m_iPlotIndex);
            BestPlotEntry::ScoreValues eScore = BestPlotEntry::NONE;
            if (ePlotRevealedState == GameCore::RevealedState(1)) {
                eScore = BestPlotEntry::REVEALED;
            } else if (ePlotRevealedState == GameCore::RevealedState(2)) {
                const GameCore::Map::Plot::Instance* pkVisiblePlot = kMap.GetPlot(kTile.m_iPlotIndex);
                if (pkVisiblePlot && pkVisiblePlot->GetOwner() == ePlayer) eScore = BestPlotEntry::OWNER_VISIBLE;
            }
            if (eScore > kEntry.eScore) {
                kEntry.eScore = eScore;
                kEntry.iPlotIndex = kTile.m_iPlotIndex;
            }
        }
    }

    GameCore::Game::Instance& kGame = GameCore::Game::GetInstance();
    for (const GameCore::Player::CityID kCityID : kMitigatingCities) {
        kGame.GetSignals().OnCoastalFloodMitigated.Dispatch(kCityID, eLowlandType);
        GameCore::Reporting::Event::Type kType(0xe55646ce);
        GameCore::Reporting::Event::Send(kType, kCityID);
    }
    if (bSomethingFlooded) {
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>& pCoastalLowlands =
            GameCore::Definitions::GetCoastalLowlandDefinitions();
        Localization::String szMessage;
        Localization::String szSummary;
        szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_FLOODED_MESSAGE"));
        szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_FLOODED_SUMMARY"));
        const GameCore::Definition::CoastalLowland* pkLowland = pCoastalLowlands.Find(static_cast<unsigned int>(eLowlandType));
        szSummary << pkLowland->GetName();
        if (eEvent != GameCore::RandomEventTypes(-1)) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>& pRandomEvents =
                GameCore::Definitions::GetRandomEventDefinitions();
            const GameCore::Definition::RandomEvent* pkEvent = pRandomEvents.Find(static_cast<unsigned int>(eEvent));
            if (pkEvent && pkEvent->GetLongDescription()) {
                Localization::String szTemp(szSummary);
                szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUMMARY_TEMPLATE"));
                szSummary << szTemp.toUTF8();
                szSummary << pkEvent->GetLongDescription();
            }
        }
        const GameCore::Player::IDList& aAliveMajors = kPlayerManager.GetAliveMajorIDs();
        uint uiPlayerIndex = 0;
        for (const GameCore::PlayerTypes ePlayer : aAliveMajors) {
            BestPlotEntry& kEntry = aBestTargetPlots[uiPlayerIndex++];
            if (kEntry.eScore == BestPlotEntry::NONE) continue;
            GameCore::PlotCoord kLocation = kMap.GetPlotXY(kEntry.iPlotIndex);
            const GameCore::Map::Player::Visibility::Instance& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
            if (!playerVisibility.IsVisible(kLocation)) kLocation.SetInvalid();
            GameCore::Reporting::Notification::Type kNotification(0x604d1396);
            GameCore::Reporting::Notification::Send(ePlayer, kNotification, kLocation, szMessage, szSummary);
            GameCore::Reporting::Event::Type kType(0xb67b6b53);
            GameCore::Reporting::Event::Send(kType, static_cast<int>(ePlayer));
        }
    }
    const int gameTurn = kGame.GetCurrentGameTurn();
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572);
    if (log) {
        String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format("%d, COASTAL LOWLAND, FLOODED, eLowlandType = %d", gameTurn, static_cast<int>(eLowlandType));
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2def3f0
void CoastalLowlandDataHandler::SubmergeCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent) {
    int iSubmergedIndex = -1;
    const auto& aCoastalLowlands = m_aCoastalLowlands.get();
    for (const auto& kTile : aCoastalLowlands) {
        if (kTile.m_eLowland != eLowlandType) continue;
        if (GetParent().GetPlot(kTile.m_iPlotIndex)->IsCity()) continue;
        const GameCore::Map::Plot::Instance* pkPlot = GetParent().GetPlot(kTile.m_iPlotIndex);
        if (pkPlot->GetOwner() != GameCore::PlayerTypes(-1)) {
            GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
            if (HasFloodProtection(kCityID, nullptr, nullptr)) continue;
        }
        SubmergeTile(kTile.m_iPlotIndex);
        if (iSubmergedIndex == -1) iSubmergedIndex = kTile.m_iPlotIndex;
    }
    if (iSubmergedIndex < 0) return;
    const GameCore::PlotCoord kLocation = GetParent().GetPlot(iSubmergedIndex)->GetLocation();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::CoastalLowland>& pCoastalLowlands =
        GameCore::Definitions::GetCoastalLowlandDefinitions();
    Localization::String szMessage;
    Localization::String szSummary;
    szMessage = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED_MESSAGE"));
    szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUBMERGED_SUMMARY"));
    const GameCore::Definition::CoastalLowland* pkLowland = pCoastalLowlands.Find(static_cast<unsigned int>(eLowlandType));
    szSummary << pkLowland->GetName();
    if (eEvent != GameCore::RandomEventTypes(-1)) {
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::RandomEvent>& pRandomEvents =
            GameCore::Definitions::GetRandomEventDefinitions();
        const GameCore::Definition::RandomEvent* pkEvent = pRandomEvents.Find(static_cast<unsigned int>(eEvent));
        if (pkEvent && pkEvent->GetLongDescription()) {
            Localization::String szTemp(szSummary);
            szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUMMARY_TEMPLATE"));
            szSummary << szTemp.toUTF8();
            szSummary << pkEvent->GetLongDescription();
        }
    }
    const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::List& aAliveMajors = kPlayerManager.GetAliveMajors();
    for (GameCore::Player::Instance* pkPlayer : aAliveMajors) {
        const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
        const GameCore::Map::Player::Visibility::Instance& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
        GameCore::PlotCoord kPlayerLocation = kLocation;
        if (!playerVisibility.IsVisible(kPlayerLocation)) kPlayerLocation.SetInvalid();
        GameCore::Reporting::Notification::Type kNotification(0x604d1396);
        GameCore::Reporting::Notification::Send(ePlayer, kNotification, kPlayerLocation, szMessage, szSummary);
        GameCore::Reporting::Event::Type kType(0xb67b6b53);
        GameCore::Reporting::Event::Send(kType, static_cast<int>(ePlayer));
    }
    const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572);
    if (log) {
        String::Basic logMessage;
        logMessage.Reserve(0x80);
        logMessage.Format("%d, COASTAL LOWLAND, SUBMERGED, eLowlandType = %d", gameTurn, static_cast<int>(eLowlandType));
        log->Message(logMessage.c_str());
    }
}

// Linux XP2 RVA 0x2def840
void CoastalLowlandDataHandler::SubmergeTile(int iPlotIndex) {
    GameCore::Map::IInstance& kMap = EditParent();
    GameCore::Map::Plot::Instance* pkPlot = kMap.EditPlot(iPlotIndex);
    GameCore::PlotCoord kPlotLocation = pkPlot->GetLocation();
    GameCore::Game::Instance& kGame = GameCore::Game::GetInstance();
    kGame.GetSignals().OnPlotPreSubmergedStateChanged.Dispatch(kPlotLocation, true);
    SetSubmerged(iPlotIndex, true);
    SetFlooded(iPlotIndex, false);
    if (pkPlot->GetImprovementType() != GameCore::ImprovementTypes(-1)) {
        GameCore::Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
            pkPlot, GameCore::ImprovementTypes(-1), GameCore::PlayerTypes(-1), GameCore::DirectionTypes(-1), false);
    } else {
        GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict != GameCore::DistrictTypes(-1)) {
            eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
            GameCore::Player::CityID kCityID = pkPlot->GetCityAttributes().GetOwningCity();
            GameCore::City::Instance* pkCity = GameCore::City::CManager::EditCity(kCityID);
            if (pkCity) {
                GameCore::District::Instance* pkDistrict = pkCity->EditDistricts().EditDistrictAt(kPlotLocation);
                if (pkDistrict) pkCity->EditDistricts().RemoveDistrict(pkDistrict);
            }
        }
    }
    GameCore::Map::EditInstance().GetRouteBuilder().SetRouteType(pkPlot, GameCore::RouteTypes(-1), GameCore::PlayerTypes(-1));
    GameCore::Map::Route::Manager::Edit().RemoveAllPortalsAtPlot(pkPlot->GetLocation());
    for (uint uiLayer = 0; uiLayer < 4; ++uiLayer) {
        GameCore::Map::ComponentIDFixedVector aPlotUnits = kMap.GetUnits().GetUnits(kPlotLocation, uiLayer);
        for (GameCore::Player::ComponentID kUnitID : aPlotUnits) {
            const GameCore::PlayerTypes ePlayer = kUnitID.GetPlayer();
            GameCore::Player::Units& kPlayerUnits = GameCore::Context::Globals::EditPlayer(ePlayer).EditUnits();
            GameCore::Unit::Instance* pkUnit = kPlayerUnits.Find(kUnitID.GetID());
            if (!pkUnit) continue;
            if (pkUnit->GetDefinition()->IsSpy()) {
                const GameCore::UnitOperationTypes operation = pkUnit->GetEspionage().GetOperation();
                if (operation != GameCore::UnitOperationTypes(-1)) {
                    GameCore::Unit::Operations::Manager::Edit().Clear(pkUnit);
                    GameCore::Rules::Espionage::Get().AbortMission(operation, pkUnit);
                }
            } else if (pkUnit->GetDefinition()->IsMakeTradeRoute()) {
                if (pkUnit->GetTrade().IsOnActiveRoute()) {
                    const GameCore::Player::CityID kOrigin = pkUnit->GetTrade().GetLastOriginTradeCity();
                    const GameCore::Player::CityID kDestination = pkUnit->GetTrade().GetLastDestinationTradeCity();
                    GameCore::Trade::Manager::Edit().CancelRoute(kOrigin, kDestination);
                } else {
                    GameCore::PlotCoord alternateLocation;
                    alternateLocation.SetInvalid();
                    GameCore::Trade::Manager::Edit().RelocateTrader(pkUnit, alternateLocation);
                }
            } else {
                GameCore::PlotCoord kPreferredLocation;
                const auto eResult = GameCore::Unit::Placement::IsValidLocation(
                    pkUnit->GetFormation(), pkUnit->GetLocation(), 0x10, &kPreferredLocation, 0x7fffffff,
                    std::function<bool(const GameCore::Map::Plot::Instance*, const GameCore::Unit::Instance*, const GameCore::Definition::Unit*)>());
                if (eResult == 2)
                    GameCore::Unit::Placement::Set(pkUnit->EditFormation(), kPreferredLocation, 1, 0);
            }
        }
    }
    GameCore::Map::Terrain::Builder& kTerrainBuilder = GameCore::Context::Globals::EditMap()->GetTerrainBuilder();
    kTerrainBuilder.SetFeatureType(pkPlot, GameCore::FeatureTypes(-1), GameCore::DirectionTypes(-1));
    kTerrainBuilder.SetTerrainType(pkPlot, GameCore::TerrainTypes(15));
    GameCore::Map::Resource::Builder& kResourceBuilder = GameCore::Context::Globals::EditMap()->GetResourceBuilder();
    const GameCore::ResourceTypes eOldResource = pkPlot->GetResourceType();
    kResourceBuilder.SetResourceType(pkPlot, GameCore::ResourceTypes(-1), 0);
    if (eOldResource != GameCore::ResourceTypes(-1)) {
        const GameCore::Definition::Resource* pkOldResource = GameCore::Definitions::GetResourceDefinitions().Find(static_cast<unsigned int>(eOldResource));
        if (pkOldResource && pkOldResource->GetSeaFrequency() > 0)
            kResourceBuilder.SetResourceType(pkPlot, eOldResource, 1);
    }
    GameCore::Game::GetInstance().GetSignals().OnPlotSubmergedStateChanged.Dispatch(kPlotLocation, true);
}

// Linux XP2 RVA 0x2dee610
CoastalLowland * CoastalLowlandDataHandler::EditCoastalLowLand(int iPlotIndex) {
    for (auto& plot : m_aCoastalLowlands.edit())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}

// Linux XP2 RVA 0x2defd80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::City::Instance * pkCity) {
    if (!pkCity) return;

    auto cityID = pkCity->GetComponentID();
    auto& lowlands = Manager::Edit().EditCoastalLowlands();
    // Linux XP2 RVA 0x2df1d10
    auto visit = [&lowlands, cityID](GameCore::PlotCoord location) {
        const auto* plot = GameCore::Context::Globals::EditMap()->EditPlot(location);
        if (!plot || !(plot->GetCityAttributes().GetOwningCity() == cityID)) return;

        if (lowlands.IsFlooded(plot->GetIndex())) lowlands.SetFlooded(plot->GetIndex(), false);
    };
    lowlands.EnumerateCityCoastalLowlands(cityID, visit);
}

// Linux XP2 RVA 0x2defe80
void CoastalLowlandDataHandler::ClearCoastalFlooding(const GameCore::Player::CityID kCityID) {
    ClearCoastalFlooding(City::CManager::GetCity(kCityID));
}

} // namespace GameCore::Map::Terrain
