#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
class FAutoArchive;
class FAutoArchiveHeader;
namespace GameCore::AI::BehaviorTree { class BehaviorTree; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree { class Manager; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BehaviorTree::Manager &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BehaviorTree::Manager &);
}

namespace GameCore::AI::BehaviorTree {

class Manager {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BehaviorTree::Manager &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BehaviorTree::Manager &);
    FAutoArchiveClassContainer<GameCore::AI::BehaviorTree::Manager> m_syncArchive;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnSignal;
    GameCore::Message::Handle m_turnEndSignal;
    GameCore::Message::Handle m_aiEventSignal;
    GameCore::Message::Handle m_connectionSignal;
    GameCore::Message::Handle m_disconnectionSignal;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_treeCountQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_treeNodesQuery;
    std::unique_ptr<::Database::IDatabaseQuery1, std::default_delete<::Database::IDatabaseQuery1> > m_treeNodeDataQuery;
    FAutoVariable<GameCore::AI::BehaviorTree::Blackboard, GameCore::AI::BehaviorTree::Manager> m_blackboard;
    GameCore::Player::Instance * m_player;
    GameCore::AI::TriggeredTreeVector m_triggeredTrees;
    RecycledIDContainer<GameCore::AI::BehaviorTree::BehaviorTree, 8, 16> m_behaviorTrees;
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
    GameCore::AI::BehaviorTree::BehaviorTree * CreateBehaviorTree(const ::String::Basic & treeName, const ::String::Basic & ownerName, GameCore::AI::BehaviorTree::BehaviorTree * parentTree, const char * parentTag);
    // XP2 declaration 0x26e4bf0
    GameCore::AI::BehaviorTree::BehaviorTree * CreateOneUseBehaviorTree(const ::String::Basic & treeName, const ::String::Basic & ownerName);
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
    ::Database::IDatabaseQuery1 * GetTreeCountQuery();
    ::Database::IDatabaseQuery1 * GetTreeNodeQuery();
    ::Database::IDatabaseQuery1 * GetTreeNodeDataQuery();
    // XP2 declaration 0x26e4cf0
    static FAutoArchive * CreateBehaviorTree(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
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
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x26e4060
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
namespace GameCore::AI::BehaviorTree {
inline GameCore::AI::TriggeredTreeVector & Manager::EditTriggeredTrees() {
    return m_triggeredTrees;
}
}
inline const GameCore::AI::BehaviorTree::Blackboard & GameCore::AI::BehaviorTree::Manager::GetBlackboard() const { return m_blackboard.get(); }

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b8170
inline GameCore::Player::Instance* Manager::GetOwner() {
    return m_player;
}

// Linux XP2 RVA 0x26b82a0
inline GameCore::AI::BehaviorTree::Blackboard & Manager::EditBlackboard() {
    return m_blackboard.edit();
}

} // namespace GameCore::AI::BehaviorTree
