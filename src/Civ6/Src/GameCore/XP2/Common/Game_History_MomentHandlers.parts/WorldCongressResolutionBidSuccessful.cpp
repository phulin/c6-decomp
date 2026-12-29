#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionBidSuccessful.hpp"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/WorldCongressResolutionBidSuccessful.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e81a0
bool WorldCongressResolutionBidSuccessful::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnWorldCongressResolutionBidSuccessful,
               Message::Slot(this, &WorldCongressResolutionBidSuccessful::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8210
void WorldCongressResolutionBidSuccessful::OnSignal(
    GameCore::Congress::Manager &, const GameCore::Congress::Resolution & kResolution,
    GameCore::PlayerTypes eWinningPlayer) {
    const auto momentType = GameCore::MomentTypes::MOMENT_WORLD_CONGRESS_RESOLUTION_BID_SUCCESSFUL;
    if (eWinningPlayer == GameCore::PlayerTypes::NO_PLAYER || HasMoment(momentType, eWinningPlayer))
        return;

    GameCore::Game::History::Moment moment(momentType, eWinningPlayer, GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOLUTION,
                        static_cast<int>(kResolution.GetResolutionType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::WorldCongressResolutionBidSuccessful> autoregWorldCongressResolutionBidSuccessful;
}

#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/WorldCongressResolutionVoteSuccessful.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/WorldCongressResolutionVoteSuccessful.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e82b0
bool WorldCongressResolutionVoteSuccessful::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnWorldCongressResolutionVoteSuccessful,
               Message::Slot(this, &WorldCongressResolutionVoteSuccessful::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8320
void WorldCongressResolutionVoteSuccessful::OnSignal(
    GameCore::Congress::Manager &, const GameCore::Congress::Resolution & kResolution) {
    GameCore::PlayerTypes eVoter = GameCore::PlayerTypes::NO_PLAYER;
    const auto & aPlayers = GameCore::Player::Manager::GetInstance().GetWasEverAliveIDs();
    for (const GameCore::PlayerTypes ePlayer : aPlayers) {
        if (kResolution.GetPlayerVotes(ePlayer) > 0) {
            if (eVoter != GameCore::PlayerTypes::NO_PLAYER)
                return;
            eVoter = ePlayer;
        }
    }

    const auto momentType = GameCore::MomentTypes::MOMENT_WORLD_CONGRESS_RESOLUTION_VOTE_SUCCESSFUL_AS_ONLY_VOTER;
    if (eVoter == GameCore::PlayerTypes::NO_PLAYER || HasMoment(momentType, eVoter))
        return;

    GameCore::Game::History::Moment moment(momentType, eVoter, GameCore::PlotCoord());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOLUTION,
                        static_cast<int>(kResolution.GetResolutionType()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::WorldCongressResolutionVoteSuccessful> autoregWorldCongressResolutionVoteSuccessful;
}
