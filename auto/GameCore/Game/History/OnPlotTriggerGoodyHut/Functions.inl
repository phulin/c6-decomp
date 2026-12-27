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
