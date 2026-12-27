#include "GameCore/Game/History/CityPowerGeneratedFromResource.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "String/BasicT.inl"
#include "au/GameCore/Game/History/CityPowerGeneratedFromResource.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e4de0
bool CityPowerGeneratedFromResource::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnCityPowerGeneratedFromResource,
               Message::Slot(this, &CityPowerGeneratedFromResource::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e4e50
void CityPowerGeneratedFromResource::OnSignal(const GameCore::City::Instance* pkCity,
                                               GameCore::ResourceTypes eResource) {
    if (!pkCity || eResource == GameCore::ResourceTypes::NO_RESOURCE) return;
    if (!GameCore::Definitions::GetResourceDefinitions().Find(static_cast<uint>(eResource))) return;

    GameCore::MomentTypes type = GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST_IN_WORLD;
    if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
        if (HasMoment(type, pkCity->GetOwner()) ||
            HasMoment(GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST,
                      pkCity->GetOwner()))
            return;
        type = GameCore::MomentTypes::MOMENT_CITY_POWER_GENERATED_FROM_RESOURCE_FIRST;
    }

    Moment moment(type, pkCity->GetOwner(), pkCity->GetLocation());
    moment.SetCityName(pkCity->GetName());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_RESOURCE, static_cast<int>(eResource));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::CityPowerGeneratedFromResource> autoregCityPowerGeneratedFromResource;
}
