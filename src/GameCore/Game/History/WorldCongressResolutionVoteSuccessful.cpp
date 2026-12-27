#include "GameCore/Congress/Resolution.inl"
#include "GameCore/Game/History/WorldCongressResolutionVoteSuccessful.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Message/Functions.inl"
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

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::WorldCongressResolutionVoteSuccessful> autoregWorldCongressResolutionVoteSuccessful;
}
