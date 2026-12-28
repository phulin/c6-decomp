#pragma once
#include "GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.hpp"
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
#include "GameCore/Map/Plot/Instance.hpp"
namespace GameCore::Game::History::OnPlotTriggerGoodyHut {
inline Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlotTriggerGoodyHut.Subscribe(&HandleSignal);
}
}
namespace GameCore::Game::History::OnPlotTriggerGoodyHut {
inline void HandleSignal(const Map::Plot::Instance* pkPlot, GoodyHutTypes eGoodyHutType) {
    if (!Context::Globals::EditGame()) return;
    auto& history = Manager::Edit();
    const auto* subType = Definitions::GetGoodyHutSubTypeDefinitions().Find(static_cast<uint>(eGoodyHutType));
    if (subType) {
        const auto* hut = Definitions::GetGoodyHutDefinitions().Find(subType->GetGoodyHut());
        if (hut && !hut->IsShowMoment()) return;
    }
    if (pkPlot) {
        const auto& player = Context::Globals::GetPlayer(pkPlot->GetOwner());
        Moment moment(MomentTypes::MOMENT_GOODY_HUT_TRIGGERED, player.GetID(), pkPlot->GetLocation());
        moment.SetExtraData(MomentDataTypes::MOMENT_DATA_PLAYER_ERA, static_cast<int>(player.GetID()));
        history.HandleMoment(moment);
    }
}
}
namespace GameCore::Game::History::OnPlotTriggerGoodyHut {
inline void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPlotTriggerGoodyHut.Unsubscribe(handle);
    handle.clear();
}
}
