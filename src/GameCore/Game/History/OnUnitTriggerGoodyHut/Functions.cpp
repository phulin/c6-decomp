#include "GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GoodyHut.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/OnUnitTriggerGoodyHut/Functions.cpp.h"

namespace GameCore::Game::History::OnUnitTriggerGoodyHut {

// Linux XP2 RVA 0x29e2d60
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnUnitTriggerGoodyHut.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e2dd0
void HandleSignal(const Unit::Instance* pkUnit, GoodyHutTypes eGoodyHutType) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    const auto* subType = Definitions::GetGoodyHutSubTypeDefinitions().Find(static_cast<uint>(eGoodyHutType));
    if (subType) {
        const auto* hut = Definitions::GetGoodyHutDefinitions().Find(subType->GetGoodyHut());
        if (hut && !hut->IsShowMoment()) return;
    }
    if (pkUnit) {
        const auto& player = Context::Globals::GetPlayer(pkUnit->GetOwner());
        Moment moment(MomentTypes::MOMENT_GOODY_HUT_TRIGGERED, player.GetID(), pkUnit->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetID()));
        history.HandleMoment(moment);
    }
}

// Linux XP2 RVA 0x29e2ee0
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnUnitTriggerGoodyHut.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnUnitTriggerGoodyHut
