#pragma once

#include "c6/auto_archive.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::BehaviorTree {

class Manager {
public:
    // XP2 declaration 0x2112710
    GameCore::AI::TriggeredTreeVector & EditTriggeredTrees();
    // XP2 declaration 0x26b8170
    GameCore::Player::Instance * GetOwner();
    // XP2 declaration 0x26b82a0
    GameCore::AI::BehaviorTree::Blackboard & EditBlackboard();
    // XP2 declaration 0x26b8430
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
private:
    // XP2 declaration 0x26e4060
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26e40e0
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x26e4150
    Manager();
    // XP2 declaration 0x26e4390
    ~Manager();
    // XP2 declaration 0x26e4460
    void Initialize(GameCore::Player::Instance * player);
private:
    // XP2 declaration 0x26e4490
    void InitializeLists();
    // XP2 declaration 0x26e4860
    void InitializeArchive();
public:
    // XP2 declaration 0x26e4910
    void InitializePostLoad();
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
    // XP2 declaration 0x26e4cf0
    // DWARF: static FAutoArchive * CreateBehaviorTree(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::c6::FAutoArchive * CreateBehaviorTree(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x26e4d90
    // DWARF: static bool DestroyBehaviorTree(FAutoArchiveHeader & destroyArchive);
    static bool DestroyBehaviorTree(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
    // XP2 declaration 0x26e4e00
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x26e4ea0
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
private:
    // XP2 declaration 0x26e4fc0
    void OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    // XP2 declaration 0x26e5300
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
public:
    // XP2 declaration 0x26e5350
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x26e53a0
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
private:
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::Manager>"> m_syncArchive;  // 0x0
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_turnSignal;  // 0xa8
    xp2::Type<"GameCore::Message::Handle"> m_turnEndSignal;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_aiEventSignal;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_connectionSignal;  // 0xd8
    xp2::Type<"GameCore::Message::Handle"> m_disconnectionSignal;  // 0xe8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_treeCountQuery;  // 0xf8
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_treeNodesQuery;  // 0x100
    xp2::Type<"std::__1::unique_ptr<Database::IDatabaseQuery1, std::__1::default_delete<Database::IDatabaseQuery1> >"> m_treeNodeDataQuery;  // 0x108
    xp2::Type<"FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager>"> m_blackboard;  // 0x110
    GameCore::Player::Instance * m_player;  // 0x338
    GameCore::AI::TriggeredTreeVector m_triggeredTrees;  // 0x340
    xp2::Type<"RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8, 16>"> m_behaviorTrees;  // 0x358
};

} // namespace GameCore::AI::BehaviorTree
