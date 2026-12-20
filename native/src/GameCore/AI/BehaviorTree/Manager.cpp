#include "FAutoVariableAccess.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/AiEvent.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2112710
GameCore::AI::TriggeredTreeVector & Manager::EditTriggeredTrees() {
    return m_triggeredTrees;
}

// Linux XP2 RVA 0x26b8170
GameCore::Player::Instance * Manager::GetOwner() {
    return m_player;
}

// Linux XP2 RVA 0x26b82a0
GameCore::AI::BehaviorTree::Blackboard & Manager::EditBlackboard() {
    return m_blackboard.edit();
}

// Linux XP2 RVA 0x26e4910
void Manager::InitializePostLoad() {
    for (auto& tree : m_behaviorTrees) tree.InitializePostLoad();
}

// Linux XP2 RVA 0x26e4990
void Manager::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    Reset();
}

// Linux XP2 RVA 0x26e4bf0
GameCore::AI::BehaviorTree::BehaviorTree * Manager::CreateOneUseBehaviorTree(const ::String::Basic & treeName, const ::String::Basic & ownerName) {
    auto* tree = CreateBehaviorTree(treeName, ownerName, nullptr, nullptr);
    if (tree) tree->MakeTemporary();
    return tree;
}

// Linux XP2 RVA 0x26e4d90
bool Manager::DestroyBehaviorTree(FAutoArchiveHeader & destroyArchive) {
    const Player::ComponentID id{destroyArchive.GetID()};
    auto& manager = Context::Globals::GetPlayer(id.GetPlayer()).GetBehaviorTreeManager();
    // The archive callback looks up the physical slot, unlike FindById.
    if (!manager.m_behaviorTrees.Find(id.GetID())) return false;
    manager.m_behaviorTrees.Remove(id.GetID());
    return true;
}

} // namespace GameCore::AI::BehaviorTree

// Linux XP2 RVA 0x26b8430
const GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::Manager::GetBlackboard() const { return m_blackboard.get(); }
