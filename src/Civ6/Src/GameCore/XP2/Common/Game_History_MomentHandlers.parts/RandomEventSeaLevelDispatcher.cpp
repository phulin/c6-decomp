#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RandomEventSeaLevelDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "au/GameCore/Game/History/RandomEventSeaLevelDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e6b80
bool RandomEventSeaLevelDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnRandomEventSeaLevel,
               Message::Slot(this, &RandomEventSeaLevelDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e6bf0
void RandomEventSeaLevelDispatcher::OnSignal(GameCore::RandomEventTypes eRandomEvent) {
    if (eRandomEvent == GameCore::RandomEventTypes::NO_RANDOM_EVENT) return;

    for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        Moment moment(MomentTypes::MOMENT_CLIMATE_CHANGE_PHASE, ePlayer, PlotCoord());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_RANDOM_EVENT,
                            static_cast<int>(eRandomEvent));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RandomEventSeaLevelDispatcher> autoregRandomEventSeaLevelDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ReligionFoundedMomentDispatcher.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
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
        static_cast<int>(Context::Globals::GetPlayer(ePlayer).GetReligion().GetGreatPersonFounder()));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ReligionFoundedMomentDispatcher> autoregReligionFoundedMomentDispatcher;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/RiverFloodMitigated.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::RiverFloodMitigated> autoregRiverFloodMitigated;
}
