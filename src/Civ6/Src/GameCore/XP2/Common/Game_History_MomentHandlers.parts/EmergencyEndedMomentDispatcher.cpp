#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/EmergencyEndedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/EmergencyEndedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5ba0
bool EmergencyEndedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnEmergencyEnded,
               Message::Slot(this, &EmergencyEndedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5c10
void EmergencyEndedMomentDispatcher::OnSignal(
        GameCore::PlayerTypes eTarget, GameCore::EmergencyTypes eEmergency,
        int iStartingTurn) {
    if (!Context::Globals::GetGame()) return;

    auto&& v_ = Emergency::Manager::Get();
    const auto* emergency = v_.GetEmergency(
        eTarget, eEmergency, iStartingTurn);
    if (!emergency) return;

    const auto* alliance = Definitions::GetEmergencyAllianceDefinitions().Find(
        static_cast<uint32_t>(eEmergency));
    if (!alliance) return;

    const auto* xp2Alliance = Definitions::GetEmergencyAlliance_XP2Definitions().Find(
        alliance->GetEmergencyTypeHash());
    if (!xp2Alliance || !xp2Alliance->IsHostile()) return;

    if (!emergency->IsGoalCompleted()) {
        Moment moment(MomentTypes::MOMENT_EMERGENCY_WON_AS_TARGET,
                      emergency->GetTarget(), PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_EMERGENCY,
                            static_cast<int>(eEmergency));
        HandleMoment(moment);
    } else {
        for (auto member = emergency->GetMemberPlayers();
             member != emergency->GetMemberPlayersEnd(); ++member) {
            if (!member) continue;

            Moment moment(MomentTypes::MOMENT_EMERGENCY_WON_AS_MEMBER,
                          *member, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_EMERGENCY,
                                static_cast<int>(eEmergency));
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                                static_cast<int>(emergency->GetTarget()));
            HandleMoment(moment);
        }
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::EmergencyEndedMomentDispatcher> autoregEmergencyEndedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/GameEraChangedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "au/GameCore/Game/History/GameEraChangedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5dd0
bool GameEraChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnGameEraChanged,
               Message::Slot(this, &GameEraChangedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5e40
void GameEraChangedMomentDispatcher::OnSignal(GameCore::EraTypes,
                                               GameCore::EraTypes eNewEra) {
    if (!GameCore::Context::Globals::GetGame()) return;

    const auto* configuration = GameCore::Context::Globals::GetConfiguration();
    if (!configuration) return;
    if (eNewEra == GameCore::Types::GetIndex(configuration->GetStartEra())) return;

    for (GameCore::PlayerTypes ePlayer :
         GameCore::Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        GameCore::MomentTypes eMoment;
        if (GameCore::Game::Eras::Get().HasHeroicGoldenAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_HEROIC_AGE;
        } else if (GameCore::Game::Eras::Get().HasGoldenAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_GOLDEN_AGE;
        } else if (GameCore::Game::Eras::Get().HasDarkAge(ePlayer)) {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_DARK_AGE;
        } else {
            eMoment = GameCore::MomentTypes::MOMENT_GAME_ERA_STARTED_WITH_NORMAL_AGE;
        }

        GameCore::Game::History::Moment moment(eMoment, ePlayer, GameCore::PlotCoord());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_PLAYER_ERA,
                            static_cast<int>(eNewEra));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::GameEraChangedMomentDispatcher> autoregGameEraChangedMomentDispatcher;
}
