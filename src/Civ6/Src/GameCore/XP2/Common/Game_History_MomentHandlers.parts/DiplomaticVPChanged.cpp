#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DiplomaticVPChanged.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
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
    if (ePlayer == PlayerTypes::NO_PLAYER || iChange < 1 || !bVictoryResolution) return;

    Moment moment(MomentTypes::MOMENT_PLAYER_EARNED_DIPLOMATIC_VICTORY_POINT,
                  ePlayer, PlotCoord());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DiplomaticVPChanged> autoregDiplomaticVPChanged;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/DisloyalCityKeptMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "au/GameCore/Game/History/DisloyalCityKeptMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e5820
bool DisloyalCityKeptMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDisloyalCityKept,
               Message::Slot(this, &DisloyalCityKeptMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5890
void DisloyalCityKeptMomentDispatcher::OnSignal(
        GameCore::PlayerTypes eNewOwner, const GameCore::City::Instance* pkCity) {
    if (!pkCity) return;

    if (pkCity->GetOriginalOwner() == eNewOwner &&
        !HasMomentWithActionPlot(
            GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
            pkCity->GetLocation(), eNewOwner)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
                      eNewOwner, pkCity->GetLocation());
        HandleMoment(moment);
    }

    Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_DISLOYAL_FREE_CITY,
                  eNewOwner, pkCity->GetLocation());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DisloyalCityKeptMomentDispatcher> autoregDisloyalCityKeptMomentDispatcher;
}
