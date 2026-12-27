#include "GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"

#include "String/BasicT.inl"
#include "au/GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.cpp.h"

namespace GameCore::Game::History::OnImprovementDestroyedByUnit {

// Linux XP2 RVA 0x29e1f50
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e1fc0
void HandleSignal(ImprovementTypes eImprovementType, const Unit::Instance* pkUnit) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    const auto* improvement = Definitions::GetImprovementDefinitions().At(static_cast<uint>(eImprovementType));
    if (improvement->IsBarbarianCamp() && pkUnit) {
        const auto owner = pkUnit->GetOwner();
        const auto& player = Context::Globals::GetPlayer(owner);
        const auto* map = Context::Globals::GetMap();
        Player::CityID nearby;
        if (map) {
            // Linux XP2 RVA 0x29e84f0
            map->IterateNeighbors(pkUnit->GetLocation(), 6, [owner, &nearby](const Map::Plot::Instance* plot) {
                if (plot && plot->IsCity() && plot->GetOwner() == owner && nearby.IsInvalid())
                    nearby = plot->GetCityAttributes().GetOwningCity();
            });
        }
        if (nearby.IsValid()) {
            Moment moment(MomentTypes::MOMENT_BARBARIAN_CAMP_DESTROYED_NEAR_YOUR_CITY,
                          player.GetID(), pkUnit->GetLocation());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetEra()));
            const auto* city = City::CManager::GetCity(nearby);
            if (city) moment.SetCityName(city->GetName());
            history.HandleMoment(moment);
        } else {
            Moment moment(MomentTypes::MOMENT_BARBARIAN_CAMP_DESTROYED, player.GetID(), pkUnit->GetLocation());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetEra()));
            history.HandleMoment(moment);
        }
    }
}

// Linux XP2 RVA 0x29e2200
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnImprovementDestroyedByUnit
