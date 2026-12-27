#include "GameCore/Game/History/NationalParkCreatedDispatcher.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/NationalParkCreatedDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6890
bool NationalParkCreatedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnNationalParkConstructed,
               Message::Slot(this, &NationalParkCreatedDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6900
void NationalParkCreatedDispatcher::OnSignal(PlayerTypes ePlayer,
                                              PlotCoord kLocation) {
    if (ePlayer == PlayerTypes::NO_PLAYER || !kLocation.IsValid()) return;

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_NATIONAL_PARK_CREATED_FIRST_IN_WORLD;
    const MomentTypes eMoment =
        HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)
            ? MomentTypes::MOMENT_NATIONAL_PARK_CREATED
            : eFirstInWorld;
    Moment moment(eMoment, ePlayer, kLocation);
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::NationalParkCreatedDispatcher> autoregNationalParkCreatedDispatcher;
}
