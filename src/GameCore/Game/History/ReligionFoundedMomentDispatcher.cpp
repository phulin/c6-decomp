#include "GameCore/Game/History/ReligionFoundedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "au/GameCore/Game/History/ReligionFoundedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6cb0
bool ReligionFoundedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnReligionFounded,
               Message::Slot(this, &ReligionFoundedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6d20
void ReligionFoundedMomentDispatcher::OnSignal(PlayerTypes ePlayer,
                                                ReligionTypes eReligion) {
    auto* game = Context::Globals::EditGame();
    if (ePlayer == PlayerTypes::NO_PLAYER || !game) return;

    auto& player = Context::Globals::GetPlayer(ePlayer);
    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_RELIGION_FOUNDED_FIRST_IN_WORLD;
    const MomentTypes eMoment =
        HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)
            ? MomentTypes::MOMENT_RELIGION_FOUNDED
            : eFirstInWorld;
    Moment moment(eMoment, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RELIGION,
                        static_cast<int>(eReligion));
    moment.SetExtraData(
        MomentDataTypes::MOMENT_DATA_GREAT_PERSON_INDIVIDUAL,
        static_cast<int>(player.GetReligion().GetGreatPersonFounder()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ReligionFoundedMomentDispatcher> autoregReligionFoundedMomentDispatcher;
}
