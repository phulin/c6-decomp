#include "GameCore/Game/History/DiplomaticVPChanged.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/DiplomaticVPChanged.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5740
bool DiplomaticVPChanged::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDiplomaticVPChanged,
               Message::Slot(this, &DiplomaticVPChanged::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e57b0
void DiplomaticVPChanged::OnSignal(PlayerTypes ePlayer, int iChange, bool bVictoryResolution) {
    if (ePlayer == PlayerTypes::NO_PLAYER || iChange <= 0 || !bVictoryResolution) return;

    Moment moment(MomentTypes::MOMENT_PLAYER_EARNED_DIPLOMATIC_VICTORY_POINT,
                  ePlayer, PlotCoord());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DiplomaticVPChanged> autoregDiplomaticVPChanged;
}
