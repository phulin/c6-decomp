#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/City/Growth.hpp"
#include <deque>
#include <map>

namespace Simulation::Initialization { struct StartingGrants; }

#include "FAutoArchive.hpp"
#include "Database/Interfaces.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/TriggeredTreeInfo.hpp"
#include "Types/Vector.hpp"

#include <memory>

namespace GameCore::AI::BehaviorTree {

class Manager {
public:
    // XP2 declaration 0x2112710
    GameCore::AI::TriggeredTreeVector & EditTriggeredTrees();
    GameCore::Player::Instance * GetOwner();
    GameCore::AI::BehaviorTree::Blackboard & EditBlackboard();
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
private:
    // XP2 declaration 0x26e4060
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x26e40e0
    void Read(Serialization::IStream & stream);
public:
    Manager();
    ~Manager();
    void Initialize(GameCore::Player::Instance * player);
private:
    void InitializeLists();
    void InitializeArchive();
public:
    // XP2 declaration 0x26e4910
    void InitializePostLoad();
    void Uninitialize();
    void Reset();
    BehaviorTree* CreateBehaviorTree(const std::string& treeName, const std::string& ownerName,
                                          BehaviorTree* parentTree, const char* parentTag);
    BehaviorTree* CreateOneUseBehaviorTree(const std::string& treeName, const std::string& ownerName);
    void DestroyTree(unsigned id, unsigned operationId);
    void RemoveTree(unsigned id);
    GameCore::AI::BehaviorTree::BehaviorTree * FindById(unsigned id);
    const GameCore::AI::BehaviorTree::BehaviorTree * FindById(unsigned id) const;
    // XP2 declaration 0x26e4cf0
    // DWARF: static FAutoArchive * CreateBehaviorTree(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::FAutoArchive * CreateBehaviorTree(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x26e4d90
    // DWARF: static bool DestroyBehaviorTree(FAutoArchiveHeader & destroyArchive);
    static bool DestroyBehaviorTree(::FAutoArchiveHeader & destroyArchive);
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
private:
    // XP2 declaration 0x26e4fc0
    void OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    // XP2 declaration 0x26e5300
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
public:
    // XP2 declaration 0x26e5350
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
private:
    ::FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::Manager> m_syncArchive{*this, "AI::BehaviorTree::Manager"};  // 0x0
    GameCore::Message::Handle m_turnActivatedSignal;  // 0x98
    GameCore::Message::Handle m_turnSignal;  // 0xa8
    GameCore::Message::Handle m_turnEndSignal;  // 0xb8
    GameCore::Message::Handle m_aiEventSignal;  // 0xc8
    GameCore::Message::Handle m_connectionSignal;  // 0xd8
    GameCore::Message::Handle m_disconnectionSignal;  // 0xe8
    std::unique_ptr<Database::IDatabaseQuery1> m_treeCountQuery;  // 0xf8
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodesQuery;  // 0x100
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodeDataQuery;  // 0x108
    Blackboard m_blackboard;  // 0x110
    GameCore::Player::Instance* m_player{};  // 0x338
    GameCore::AI::TriggeredTreeVector m_triggeredTrees;  // 0x340
    std::map<unsigned, BehaviorTree> m_behaviorTrees;
    unsigned capacity{}, generation{};
    std::deque<unsigned> freeSlots;
    void recycle(unsigned slot);
    std::shared_ptr<int> connection;
    void sweep(Control::ControlPriority);
public:
    // Borrowed game data for the configured paths. Owners outlive this manager.
    const Factory* factory{};
    GameCore::Game::Instance* game{};
    Simulation::Initialization::StartingGrants* grants{};
    GameCore::Barbarian::Manager* barbarians{};
    Control::Factory* controlFactory{};
    std::span<const Definition::Difficulty> difficulties;
    int currentTurn() const;
    int adjustTurns(int turns) const;
    BehaviorTree& install(unsigned id, std::string name, unsigned count, Control::ControlPriority priority);
};

} // namespace GameCore::AI::BehaviorTree
