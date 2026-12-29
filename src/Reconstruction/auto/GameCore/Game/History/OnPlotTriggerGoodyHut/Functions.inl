#pragma once
#include "Reconstruction/inc/GameCore/Game/History/OnPlotTriggerGoodyHut/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHutSubType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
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
