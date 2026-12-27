#include "GameCore/Game/History/RiverFloodMitigated.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/RiverFloodMitigated.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6e00
bool RiverFloodMitigated::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRiverFloodMitigated,
               Message::Slot(this, &RiverFloodMitigated::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6e70
void RiverFloodMitigated::OnSignal(PlayerTypes eMitigatingPlayer,
                                   NamedRiverTypes eFloodingRiver,
                                   RandomEventTypes) {
    if (eMitigatingPlayer == PlayerTypes::NO_PLAYER ||
        eFloodingRiver == NamedRiverTypes::NO_NAMED_RIVER) {
        return;
    }

    const MomentTypes eMoment = MomentTypes::MOMENT_MITIGATED_RIVER_FLOOD;
    if (HasMoment(eMoment, eMitigatingPlayer)) return;

    Moment moment(eMoment, eMitigatingPlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_NAMED_RIVER,
                        static_cast<int>(eFloodingRiver));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RiverFloodMitigated> autoregRiverFloodMitigated;
}
