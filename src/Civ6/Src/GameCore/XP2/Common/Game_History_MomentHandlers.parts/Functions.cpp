#include "Reconstruction/inc/GameCore/Game/History/OnFindWonder/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "au/GameCore/Game/History/OnFindWonder/Functions.cpp.h"

namespace GameCore::Game::History::OnFindWonder {

// Linux XP2 RVA 0x29e1d50
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnFindWonder.Subscribe(&HandleSignal);
}

} // namespace GameCore::Game::History::OnFindWonder

#include "Reconstruction/inc/GameCore/Game/History/OnImprovementDestroyedByUnit/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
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

} // namespace GameCore::Game::History::OnImprovementDestroyedByUnit
