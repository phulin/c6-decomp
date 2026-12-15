#pragma once

#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "RecycledIDContainer.hpp"
#include "Serialization/BehaviorTreeStream.hpp"

namespace Simulation::CityCommandRequests { struct World; }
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
    GameCore::AI::TriggeredTreeVector & EditTriggeredTrees();
    GameCore::Player::Instance * GetOwner();
    GameCore::AI::BehaviorTree::Blackboard & EditBlackboard();
    const GameCore::AI::BehaviorTree::Blackboard & GetBlackboard() const;
private:
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Manager&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Manager&);
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
public:
    Manager();
    ~Manager();
    void Initialize(GameCore::Player::Instance * player);
private:
    friend struct Control::Manager;
    void InitializeLists();
    void bindTurns(bool postLoad);
    void InitializeArchive();
public:
    void InitializePostLoad();
    void Uninitialize();
    void Reset();
    BehaviorTree* CreateBehaviorTree(const String::Basic& treeName, const String::Basic& ownerName,
                                     BehaviorTree* parentTree, const char* parentTag);
    BehaviorTree* CreateOneUseBehaviorTree(const String::Basic& treeName, const String::Basic& ownerName);
    void DestroyTree(unsigned id, unsigned operationId);
    void RemoveTree(unsigned id);
    GameCore::AI::BehaviorTree::BehaviorTree * FindById(unsigned id);
    const GameCore::AI::BehaviorTree::BehaviorTree * FindById(unsigned id) const;
    // XP2 declaration 0x26e4cf0
    // DWARF: static FAutoArchive * CreateBehaviorTree(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::FAutoArchive * CreateBehaviorTree(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static bool DestroyBehaviorTree(::FAutoArchiveHeader & destroyArchive);
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
private:
    void OnAiEvent(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
public:
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    void DoTurnEnd(GameCore::AI::Control::ControlPriority priority);
private:
    ::FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::Manager> m_syncArchive;  // 0x0
    GameCore::Message::Handle m_turnActivatedSignal;  // 0x98
    GameCore::Message::Handle m_turnSignal;  // 0xa8
    GameCore::Message::Handle m_turnEndSignal;  // 0xb8
    GameCore::Message::Handle m_aiEventSignal;  // 0xc8
    GameCore::Message::Handle m_connectionSignal;  // 0xd8
    GameCore::Message::Handle m_disconnectionSignal;  // 0xe8
    std::unique_ptr<Database::IDatabaseQuery1> m_treeCountQuery;  // 0xf8
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodesQuery;  // 0x100
    std::unique_ptr<Database::IDatabaseQuery1> m_treeNodeDataQuery;  // 0x108
    FAutoVariable<Blackboard, Manager> m_blackboard{"m_blackboard", m_syncArchive};  // 0x110
    GameCore::Player::Instance* m_player{};  // 0x338
    GameCore::AI::TriggeredTreeVector m_triggeredTrees;  // 0x340
    RecycledIDContainer<BehaviorTree, 8, 16> m_behaviorTrees;  // 0x358
    std::shared_ptr<int> connection;
    void sweep(Control::ControlPriority);
public:
    // Borrowed game data for the configured paths. Owners outlive this manager.
    GameCore::Game::Instance* game{};
    Simulation::Initialization::StartingGrants* grants{};
    GameCore::Barbarian::Manager* barbarians{};
    const Simulation::CityCommandRequests::World* cityCommands{};
    std::span<const Definition::Difficulty> difficulties;
    int currentTurn() const;
    int adjustTurns(int turns) const;
    BehaviorTree& install(unsigned id, std::string name, unsigned count, Control::ControlPriority priority);
};

} // namespace GameCore::AI::BehaviorTree
