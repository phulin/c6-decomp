#pragma once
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
namespace GameCore::Game::History::OnImprovementDestroyedByUnit {
inline void UnsubscribeFromSignal(Message::Handle handle) {
    if (Game::IsInstanced()) Game::GetInstance().GetSignals().OnImprovementDestroyedByUnit.Unsubscribe(handle);
    handle.clear();
}
}
