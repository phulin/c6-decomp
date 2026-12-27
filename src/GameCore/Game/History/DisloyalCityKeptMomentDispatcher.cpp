#include "GameCore/Game/History/DisloyalCityKeptMomentDispatcher.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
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

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DisloyalCityKeptMomentDispatcher> autoregDisloyalCityKeptMomentDispatcher;
}
