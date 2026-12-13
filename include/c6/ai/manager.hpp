#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::Manager
namespace GameCore::AI::BehaviorTree {
class Manager {
public:
    // XP2 declaration 0x26e4150
    Manager();
    // XP2 declaration 0x26e4390
    ~Manager();
    // XP2 declaration 0x26e4460
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x26e4910
    void InitializePostLoad();
    // XP2 declaration 0x26e5350
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x26e4990
    void Uninitialize();
    // XP2 declaration 0x26e49b0
    void Reset();
    // XP2 declaration 0x26e4ae0
    GameCore::AI::BehaviorTree::BehaviorTree * CreateBehaviorTree(const String::Basic & treeName, const String::Basic & ownerName, GameCore::AI::BehaviorTree::BehaviorTree * parentTree, const char * parentTag);
    // XP2 declaration 0x26e4bf0
    GameCore::AI::BehaviorTree::BehaviorTree * CreateOneUseBehaviorTree(const String::Basic & treeName, const String::Basic & ownerName);
    // XP2 declaration 0x26e4c10
    void DestroyTree(GameCore::IDType id, GameCore::IDType operationId);
    // XP2 declaration 0x26e4c50
    void RemoveTree(GameCore::IDType id);
    // XP2 declaration 0x26e4c70
    GameCore::AI::BehaviorTree::BehaviorTree * FindById(GameCore::IDType id);
    // XP2 declaration 0x26e4cb0
    const GameCore::AI::BehaviorTree::BehaviorTree * FindById(GameCore::IDType id) const;
    // XP2 declaration 0x26e4e00
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x26e4ea0
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26e53a0
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x26b8170
    GameCore::Player::Instance * GetOwner();
    // XP2 declaration 0x26b8430
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
    // XP2 declaration 0x26b82a0
    GameCore::AI::BehaviorTree::Blackboard & EditBlackboard();
    // XP2 declaration 0x2112710
    GameCore::AI::TriggeredTreeVector & EditTriggeredTrees();
    // No separate body
    Database::IDatabaseQuery1 * GetTreeCountQuery();
    // No separate body
    Database::IDatabaseQuery1 * GetTreeNodeQuery();
    // No separate body
    Database::IDatabaseQuery1 * GetTreeNodeDataQuery();
    // XP2 declaration 0x26e4cf0
    static FAutoArchive * CreateBehaviorTree(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x26e4d90
    static bool DestroyBehaviorTree(FAutoArchiveHeader & destroyArchive);
private:
    // XP2 declaration 0x26e4860
    void InitializeArchive();
    // XP2 declaration 0x26e4490
    void InitializeLists();
    // XP2 declaration 0x26e4fc0
    void OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    // XP2 declaration 0x26e5300
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
    // XP2 declaration 0x26e40e0
    void Read(Serialization::IStream & stream);
    // XP2 declaration 0x26e4060
    void Write(Serialization::OStream & stream) const;
    FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::Manager> m_syncArchive;  // offset 0x0
    GameCore::Message::Handle m_turnActivatedSignal;  // offset 0x98
    GameCore::Message::Handle m_turnSignal;  // offset 0xa8
    GameCore::Message::Handle m_turnEndSignal;  // offset 0xb8
    GameCore::Message::Handle m_aiEventSignal;  // offset 0xc8
    GameCore::Message::Handle m_connectionSignal;  // offset 0xd8
    GameCore::Message::Handle m_disconnectionSignal;  // offset 0xe8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_treeCountQuery;  // offset 0xf8
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_treeNodesQuery;  // offset 0x100
    std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> > m_treeNodeDataQuery;  // offset 0x108
    FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager> m_blackboard;  // offset 0x110
    GameCore::Player::Instance * m_player;  // offset 0x338
    GameCore::AI::TriggeredTreeVector m_triggeredTrees;  // offset 0x340
    RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8, 16> m_behaviorTrees;  // offset 0x358
};
}
#endif // XP2 scaffold
