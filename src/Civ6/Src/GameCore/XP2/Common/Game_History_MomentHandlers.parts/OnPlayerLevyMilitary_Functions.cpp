#include "Reconstruction/inc/GameCore/Game/History/OnPlayerLevyMilitary/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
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

} // namespace GameCore::Game::History::OnPlayerLevyMilitary
