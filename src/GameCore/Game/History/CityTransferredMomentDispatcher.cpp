#include "GameCore/Game/History/CityTransferredMomentDispatcher.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Game/History/CityTransferredMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4fa0
bool CityTransferredMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityTransferred,
               Message::Slot(this, &CityTransferredMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e5010
void CityTransferredMomentDispatcher::OnSignal(
        const GameCore::City::Instance* pkCity, GameCore::PlayerTypes eNewOwner,
        GameCore::CityTransferTypes eTransfer) {
    if (!pkCity || eNewOwner == GameCore::PlayerTypes::NO_PLAYER) return;

    const auto owner = pkCity->GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    const auto originalOwner = pkCity->GetOriginalOwner();
    if (eTransfer != GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY &&
        originalOwner == eNewOwner &&
        !HasMomentWithActionPlot(
            GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
            pkCity->GetLocation(), eNewOwner)) {
        Moment moment(GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_TO_ORIGINAL_OWNER,
                      eNewOwner, pkCity->GetLocation());
        HandleMoment(moment);
    }

    if (player.IsMajor()) {
        auto type = GameCore::MomentTypes::NO_MOMENT;
        if (pkCity->IsOriginalCapital() && pkCity->GetOriginalOwner() == owner &&
            pkCity->GetOriginalOwner() != eNewOwner) {
            type = GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_FOREIGN_CAPITAL;
        }
        if (player.GetCities().GetCount() <= 1) {
            type = GameCore::MomentTypes::MOMENT_CITY_TRANSFERRED_PLAYER_DEFEATED;
        }
        if (type == GameCore::MomentTypes::NO_MOMENT) return;

        Moment moment(type, eNewOwner, pkCity->GetLocation());
        moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_TARGET_PLAYER,
                            static_cast<int>(owner));
        HandleMoment(moment);
    }
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityTransferredMomentDispatcher> autoregCityTransferredMomentDispatcher;
}
