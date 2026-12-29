#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
