#include "GameCore/Game/History/CityPopulationChangedMomentDispatcher.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "String/BasicT.inl"
#include "au/GameCore/Game/History/CityPopulationChangedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4b80
bool CityPopulationChangedMomentDispatcher::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPopulationChanged,
               Message::Slot(this, &CityPopulationChangedMomentDispatcher::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4bf0
void CityPopulationChangedMomentDispatcher::OnSignal(const City::Instance* city, int iChange) {
    const int population = city->GetPopulation();
    const int previousPopulation = population - iChange;
    const auto owner = city->GetOwner();

    MomentTypes type;
    if (population >= 25 && previousPopulation <= 24) {
        type = MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_EXTRA_LARGE_FIRST, owner)) return;
        }
    } else if (population >= 20 && previousPopulation <= 19) {
        type = MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_LARGE_FIRST, owner)) return;
        }
    } else if (population >= 15 && previousPopulation <= 14) {
        type = MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_MEDIUM_FIRST, owner)) return;
        }
    } else if (population >= 10 && previousPopulation <= 9) {
        type = MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST_IN_WORLD;
        if (HasMoment(type, PlayerTypes::NO_PLAYER)) {
            if (HasMoment(type, owner)) return;
            type = MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST;
            if (HasMoment(MomentTypes::MOMENT_CITY_SIZE_SMALL_FIRST, owner)) return;
        }
    } else {
        return;
    }
    Moment moment(type, owner, PlotCoord());
    if (city) moment.SetCityName(city->GetName());
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityPopulationChangedMomentDispatcher> autoregCityPopulationChangedMomentDispatcher;
}
