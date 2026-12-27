#include "GameCore/Game/History/InquisitionLaunchedMomentDispatcher.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/InquisitionLaunchedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6770
bool InquisitionLaunchedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnInquisitionLaunched,
               Message::Slot(this, &InquisitionLaunchedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e67e0
void InquisitionLaunchedMomentDispatcher::OnSignal(PlayerTypes ePlayer,
                                                    ReligionTypes eReligion) {
    if (ePlayer == PlayerTypes::NO_PLAYER ||
        eReligion == ReligionTypes::NO_RELIGION) {
        return;
    }

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_INQUISITION_LAUNCHED_FIRST_IN_WORLD;
    const MomentTypes eMoment =
        HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)
            ? MomentTypes::MOMENT_INQUISITION_LAUNCHED
            : eFirstInWorld;
    Moment moment(eMoment, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RELIGION,
                        static_cast<int>(eReligion));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::InquisitionLaunchedMomentDispatcher> autoregInquisitionLaunchedMomentDispatcher;
}
