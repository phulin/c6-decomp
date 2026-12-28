#pragma once
#include "GameCore/AI/BoostSupportFunctions.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/UnitReference.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/AI/BoostSupport.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Resource/Manager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Utilities/Functions.hpp"
namespace GameCore::AI {
inline bool BoostSupportFunctions::NoCampKnowledge(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    return !player.GetTargets().GetKnowledgeBase().NumKnownCamps();
}
}
namespace GameCore::AI {
inline bool BoostSupportFunctions::HasTradeRoute(const GameCore::Definition::Boost &, const GameCore::Player::Instance & player) {
    return player.GetTrade().CountOutgoingRoutes() < player.GetTrade().GetOutgoingRouteCapacity();
}
}
namespace GameCore::AI {
inline bool BoostSupportFunctions::NoTechFor(const GameCore::Definition::Boost & boost, const GameCore::Player::Instance & player) {
    if (!boost.GetBuildingReference()) return true;
    const auto building = static_cast<BuildingTypes>(boost.GetBuildingReference()->GetCollectionIndex());
    return !player.GetTechs().HasTechFor(building);
}
}
