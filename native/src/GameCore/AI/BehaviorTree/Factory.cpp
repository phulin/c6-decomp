#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Blackboard.hpp"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BehaviorTree.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e02e0
GameCore::AI::BehaviorTree::Factory * Factory::CreateComponent() {
    return new Factory;
}

// Linux XP2 RVA 0x26e0d00
void Factory::Uninitialize() {
    Reset();
}

// Linux XP2 RVA 0x26e1fe0
Factory::FactoryNodeData::FactoryNodeData(::Database::IDatabaseQuery1 * query) {
    Index = query->GetInt(0);
    Type = query->GetInt(1);
    Tag = query->GetText(2);
    Default = query->GetText(3);
}

} // namespace GameCore::AI::BehaviorTree
