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
#include "au/GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.cpp.h"

namespace GameCore::Game::History::OnPlotTriggerGoodyHut {

// Linux XP2 RVA 0x29e2f20
Message::Handle SubscribeToSignal() {
    return Game::GetInstance().GetSignals().OnPlotTriggerGoodyHut.Subscribe(&HandleSignal);
}

// Linux XP2 RVA 0x29e2f90
void HandleSignal(const Map::Plot::Instance* pkPlot, GoodyHutTypes eGoodyHutType) {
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

// Linux XP2 RVA 0x29e30a0
void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnPlotTriggerGoodyHut.Unsubscribe(handle);
    handle.clear();
}

} // namespace GameCore::Game::History::OnPlotTriggerGoodyHut
