#include "GameCore/Congress/Resolution.inl"
#include "GameCore/Game/History/WorldCongressResolutionBidSuccessful.hpp"
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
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

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::WorldCongressResolutionBidSuccessful> autoregWorldCongressResolutionBidSuccessful;
}
