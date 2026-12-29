#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "au/GameCore/Map/Terrain/CoastalLowlandFlooding.cpp.h"
#include <EASTL/set.h>

namespace GameCore::Map {

} // namespace GameCore::Map

namespace GameCore::Map::Terrain {

// Linux XP2 RVA 0x2deead0
void CoastalLowlandDataHandler::FloodCoast(GameCore::CoastalLowlandTypes eLowlandType, GameCore::RandomEventTypes eEvent) {
    struct BestPlotEntry {
        enum class ScoreValues : uint { NONE, REVEALED, VISIBLE, OWNED, BEST = OWNED };
        bool bIsOwnedByPlayer;
        int iIndex;
        ScoreValues eScore;
        // Linux XP2 RVA 0x2df1630
        BestPlotEntry() : iIndex(-1), eScore(ScoreValues::NONE) {}
    };

    const GameCore::Map::Instance& kMap = GetParent();
    using CityIDSet = eastl::set<GameCore::Player::CityID>;
    CityIDSet kMitigatingCities;
    eastl::vector<BestPlotEntry> aBestTargetPlots;
    const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
    aBestTargetPlots.resize(kPlayerManager.GetAliveMajorsCount());
    bool bSomethingFlooded = false;
    const auto& aCoastalLowlands = m_aCoastalLowlands.get();
    for (const auto& kTile : aCoastalLowlands) {
        if (kTile.m_eLowland == eLowlandType && !GetParent().GetPlot(kTile.m_iPlotIndex)->IsCity()) {
            bool bMitigated = false;
            GameCore::Player::CityID kCityID =
                kMap.GetPlotUnchecked(kTile.m_iPlotIndex)->GetCityAttributes().GetOwningCity();
            if (kCityID.IsValid()) {
                if (kMitigatingCities.find(kCityID) == kMitigatingCities.end()) {
                    if (HasFloodProtection(kCityID, nullptr, nullptr)) {
                        kMitigatingCities.insert(
                            static_cast<const GameCore::Player::CityID&>(kCityID));
                        bMitigated = true;
                    }
                } else {
                    bMitigated = true;
                }
            }
            if (bMitigated) continue;
            FloodTile(kTile.m_iPlotIndex);
            bSomethingFlooded = true;
            uint uiPlayerIndex = 0;
            for (const GameCore::PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
                BestPlotEntry& kEntry = aBestTargetPlots[uiPlayerIndex++];
                if (kEntry.eScore != BestPlotEntry::ScoreValues::BEST) {
                    GameCore::RevealedState ePlotRevealedState = kMap.GetPlayerVisibility(ePlayer).GetRevealedState(kTile.m_iPlotIndex);
                    BestPlotEntry::ScoreValues eScore = BestPlotEntry::ScoreValues::NONE;
                    switch (ePlotRevealedState) {
                    case GameCore::RevealedState::REVEALED_VISIBLE: {
                        const auto* const pkPlot = kMap.GetPlot(kTile.m_iPlotIndex);
                        if (pkPlot && pkPlot->GetOwner() == ePlayer) eScore = BestPlotEntry::ScoreValues::OWNED;
                        break;
                    }
                    case GameCore::RevealedState::REVEALED_INVISIBLE:
                        eScore = BestPlotEntry::ScoreValues::REVEALED;
                        break;
                    default:
                        break;
                    }
                    if (eScore > kEntry.eScore) {
                        kEntry.eScore = eScore;
                        kEntry.iIndex = kTile.m_iPlotIndex;
                    }
                }
            }
        }
    }

    GameCore::Game::Instance& kGame = GameCore::Game::GetInstance();
    if (kMitigatingCities.size() > 0) {
        for (GameCore::Player::CityID kCityID : kMitigatingCities) {
            kGame.GetSignals().OnCoastalFloodMitigated.Dispatch(kCityID, eLowlandType);
            GameCore::Reporting::Event::Send(0xe55646ce, kCityID);
        }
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
            const GameCore::Definition::RandomEvent* const pkEvent = pRandomEvents.Find(static_cast<unsigned int>(eEvent));
            if (pkEvent && pkEvent->GetLongDescription()) {
                Localization::String szTemp(szSummary);
                szSummary = static_cast<const Localization::String&>(Localization::Lookup("LOC_NOTIFICATION_RISING_SEA_LEVEL_SUMMARY_TEMPLATE"));
                szSummary << szTemp.toUTF8();
                szSummary << pkEvent->GetLongDescription();
            }
        }
        uint uiPlayerIndex = 0;
        for (const GameCore::PlayerTypes ePlayer : kPlayerManager.GetAliveMajorIDs()) {
            BestPlotEntry& kEntry = aBestTargetPlots[uiPlayerIndex++];
            if (kEntry.eScore != BestPlotEntry::ScoreValues::NONE) {
                GameCore::PlotCoord kLocation = kMap.GetPlotXY(kEntry.iIndex);
                const GameCore::Map::Player::Visibility::Instance& playerVisibility = GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
                if (!playerVisibility.IsVisible(kLocation)) kLocation.SetInvalid();
                GameCore::Reporting::Notification::Send(ePlayer, 0x604d1396,
                                                        kLocation, szMessage, szSummary);
                GameCore::Reporting::Event::Send(0xb67b6b53, static_cast<int>(ePlayer));
            }
        }
        int gameTurn = kGame.GetCurrentGameTurn();
        GameCore::Interfaces::ILogFile1* log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x139cb572);
        if (log) {
            String::Basic logMessage;
            logMessage.Reserve(0x80);
            logMessage.Format("%d, COASTAL LOWLAND, FLOODED, eLowlandType = %d", gameTurn, static_cast<int>(eLowlandType));
            log->Message(logMessage.c_str());
        }
    }
}

} // namespace GameCore::Map::Terrain
