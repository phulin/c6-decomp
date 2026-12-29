#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/InquisitionLaunchedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::InquisitionLaunchedMomentDispatcher> autoregInquisitionLaunchedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/NationalParkCreatedDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::NationalParkCreatedDispatcher> autoregNationalParkCreatedDispatcher;
}
