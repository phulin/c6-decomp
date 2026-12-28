#include "GameCore/Game/History/TradingPostChangedDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "au/GameCore/Game/History/TradingPostChangedDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7240
bool TradingPostChangedDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnTradingPostChanged,
               Message::Slot(this, &TradingPostChangedDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e72b0
void TradingPostChangedDispatcher::OnSignal(const GameCore::City::Instance& city,
                                            GameCore::PlayerTypes player,
                                            bool constructed) {
    if (!constructed || player == city.GetOwner() || city.IsCityState()) return;

    {
        auto other = Context::Globals::GetPlayer(city.GetOwner()).GetCities().begin();
        const auto end = Context::Globals::GetPlayer(city.GetOwner()).GetCities().end();
        for (; other != end; ++other) {
            const auto& otherCity = *other;
            if (otherCity.GetComponentID() != city.GetComponentID() &&
                (otherCity.GetTrade().HasActiveTradingPost(player) ||
                 otherCity.GetTrade().HasInactiveTradingPost(player))) {
                return;
            }
        }
    }

    bool complete = false;
    for (const auto* candidate : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (!candidate) continue;

        bool all = true;
        for (const auto opponent : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (candidate->GetID() != opponent &&
                !candidate->GetTrade().HasTradingPostInOpponentCity(opponent, false)) {
                all = false;
                break;
            }
        }
        if (all && candidate->GetID() == player) complete = true;
    }

    if (complete) {
        const auto type = static_cast<GameCore::MomentTypes>(0x1859a943);
        if (!HasMoment(type, static_cast<GameCore::PlayerTypes>(-1))) {
            Moment moment(type, player, city.GetLocation());
            HandleMoment(moment);
        } else {
            if (HasMoment(type, player) ||
                HasMoment(static_cast<GameCore::MomentTypes>(0x53fd2135), player)) {
                return;
            }

            Moment moment(static_cast<GameCore::MomentTypes>(0x53fd2135), player,
                          city.GetLocation());
            HandleMoment(moment);
        }
    } else {
        if (HasMomentWithData(static_cast<GameCore::MomentTypes>(0x8c22ce24),
                              static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                              static_cast<int>(city.GetOwner()), player)) {
            return;
        }

        Moment moment(static_cast<GameCore::MomentTypes>(0x8c22ce24), player,
                      city.GetLocation());
        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xa6fe45c4),
                            static_cast<int>(city.GetOwner()));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::TradingPostChangedDispatcher> autoregTradingPostChangedDispatcher;
}
