#include "GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "au/GameCore/Game/History/OnPlayerLevyMilitary/Functions.cpp.h"

namespace GameCore::Game::History::OnPlayerLevyMilitary {

// Linux XP2 RVA 0x29e2730
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlayerLevyMilitary.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e27a0
void HandleSignal(PlayerTypes eLevyingPlayer, PlayerTypes eProvidingPlayer) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    if (eLevyingPlayer == PlayerTypes::NO_PLAYER || eProvidingPlayer == PlayerTypes::NO_PLAYER) return;
    const auto& player = Context::Globals::GetPlayer(eLevyingPlayer);
    const auto* capital = Context::Globals::GetPlayer(eProvidingPlayer).GetCities().GetCapitalCity();
    if (!capital) return;
    const auto* map = Context::Globals::GetMap();
    if (!map) return;

    auto enemy = PlayerTypes::NO_PLAYER;
    // Linux XP2 RVA 0x29e8620
    map->IterateNeighbors(capital->GetLocation(), 6, [&enemy, &player](const Map::Plot::Instance* plot) {
        if (plot && plot->IsCity() && player.IsAtWarWith(plot->GetOwner()) &&
            Context::Globals::GetPlayerManager().IsMajor(plot->GetOwner()))
            enemy = plot->GetOwner();
    });
    const bool noEnemy = enemy == PlayerTypes::NO_PLAYER;
    auto type = noEnemy ? MomentTypes::MOMENT_PLAYER_LEVIED_MILITARY
                        : MomentTypes::MOMENT_PLAYER_LEVIED_MILITARY_NEAR_ENEMY_CITY;
    Moment moment(type, eLevyingPlayer, capital->GetLocation());
    moment.SetExtraData(MomentDataTypes::MOMENT_DATA_CITY_STATE_PLAYER, static_cast<int>(eProvidingPlayer));
    if (!noEnemy)
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_TARGET_PLAYER, static_cast<int>(enemy));
    history.HandleMoment(moment);
}

// Linux XP2 RVA 0x29e2930
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPlayerLevyMilitary.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnPlayerLevyMilitary
