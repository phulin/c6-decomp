#pragma once
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
namespace GameCore::Player {
inline void EventManager::Reset() {}
}
namespace GameCore::Player {
inline void EventManager::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes improvement, bool wasPillaged) {
    m_pPlayer->EditResources().OnImprovementDestroyed(plot, ePreviousOwner, improvement, wasPillaged);
}
}
namespace GameCore::Player {
inline void EventManager::OnTradeRouteStarted(GameCore::Player::CityID origin, GameCore::Player::CityID destination) {
    m_pPlayer->EditInfluence().OnTradeRouteStarted(origin, destination);
}
}
