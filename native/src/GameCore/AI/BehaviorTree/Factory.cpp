#include "GameCore/AI/BehaviorTree/Functions.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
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

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e1f50
Factory::FactoryNodeDefinition::FactoryNodeDefinition(::Database::IDatabaseQuery1 * query) {
    NodeId = query->GetInt(0);
    NodeJump = query->GetInt(1);
    NodeType = int(Types::GetIndex(static_cast<NODE_TYPE>(Utilities::MakeHash(query->GetText(2)))));
    NodeShape = query->GetInt(3);
    TreeName = query->GetText(4);
}

} // namespace GameCore::AI::BehaviorTree
