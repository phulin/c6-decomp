#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/BeliefAddedToReligionMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/Game/History/BeliefAddedToReligionMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e3b60
bool BeliefAddedToReligionMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnBeliefAddedToReligion,
               Message::Slot(this, &BeliefAddedToReligionMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3bd0
void BeliefAddedToReligionMomentDispatcher::OnSignal(PlayerTypes ePlayer,
                                                     ReligionTypes eReligion,
                                                     BeliefTypes eBelief) {
    if (ePlayer == PlayerTypes::NO_PLAYER ||
        eReligion == ReligionTypes::NO_RELIGION ||
        eBelief == BeliefTypes::NO_BELIEF || !Context::Globals::GetGame()) {
        return;
    }

    if (!Game::Religion::Get().HasBeliefEachType(eReligion, ePlayer)) return;

    const MomentTypes eFirstInWorld =
        MomentTypes::MOMENT_BELIEF_ADDED_MAX_BELIEFS_REACHED_FIRST_IN_WORLD;
    MomentTypes eMoment = eFirstInWorld;
    if (HasMoment(eFirstInWorld, PlayerTypes::NO_PLAYER)) {
        if (HasMoment(eFirstInWorld, ePlayer) ||
            HasMoment(MomentTypes::MOMENT_BELIEF_ADDED_MAX_BELIEFS_REACHED,
                      ePlayer)) {
            return;
        }
        eMoment = MomentTypes::MOMENT_BELIEF_ADDED_MAX_BELIEFS_REACHED;
    }

    Moment moment(eMoment, ePlayer, PlotCoord());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RELIGION,
                        static_cast<int>(eReligion));
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_BELIEF,
                        static_cast<int>(eBelief));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::BeliefAddedToReligionMomentDispatcher> autoregBeliefAddedToReligionMomentDispatcher;
}
