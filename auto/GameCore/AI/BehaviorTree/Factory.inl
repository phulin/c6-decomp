#pragma once
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "FAutoVariableAccess.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/NodeDefinition.inl"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/BuildingPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/CivicPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/DistrictPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/AI/BehaviorTree/IdPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/ImprovementPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/TechPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Basic.hpp"
namespace GameCore::AI::BehaviorTree {
inline Factory & Factory::Edit() {
    return *static_cast<Factory *>(
        GameCore::Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::AI::BehaviorTree {
inline Factory::Factory() : m_protoypeBehaviorTrees(nullptr) {
}
}
namespace GameCore::AI::BehaviorTree {
inline Factory::~Factory() = default;
}
