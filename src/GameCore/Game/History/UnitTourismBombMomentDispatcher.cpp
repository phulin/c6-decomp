#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Game/History/UnitTourismBombMomentDispatcher.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Game/History/UnitTourismBombMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7f90
bool UnitTourismBombMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitTourismBomb,
               Message::Slot(this, &UnitTourismBombMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e8000
void UnitTourismBombMomentDispatcher::OnSignal(const GameCore::Unit::Instance* pkUnit,
                                               const GameCore::PlotCoord& kLocation,
                                               int,
                                               GameCore::RockBandResultTypes) {
    if (!pkUnit || !kLocation.IsValid()) return;

    auto type = GameCore::MomentTypes::MOMENT_UNIT_TOURISM_BOMB_FIRST_IN_WORLD;
    if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
        if (HasMoment(type, pkUnit->GetOwner())) return;
        type = GameCore::MomentTypes::MOMENT_UNIT_TOURISM_BOMB;
        if (HasMoment(type, pkUnit->GetOwner())) return;
    }

    const auto player = pkUnit->GetOwner();
    Moment moment(type, player, kLocation);
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_UNIT,
                        static_cast<int>(pkUnit->GetType()));

    if (const auto* map = GameCore::Context::Globals::GetMap()) {
        if (const auto* plot = map->GetPlot(kLocation)) {
            const auto& owningCity = plot->GetCityAttributes().GetOwningCity();
            if (owningCity.IsValid()) {
                if (const auto* city = GameCore::City::CManager::GetCity(owningCity)) {
                    GameCore::LocalizationString cityName(city->GetName());
                    moment.SetCityName(cityName);
                }
            }
        }
    }

    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitTourismBombMomentDispatcher> autoregUnitTourismBombMomentDispatcher;
}
