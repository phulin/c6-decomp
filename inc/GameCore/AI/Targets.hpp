#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct ExplorationInfo; }
namespace GameCore::AI { struct GameModifierAnalysis; }
namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::Definition { class TargetType; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/AiEvent.hpp"
#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/TargetList.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetTargetTypeDefinitions.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerIntroductionTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class Targets; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Targets &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Targets &);
}

namespace GameCore::AI {

class Targets {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Targets &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Targets &);
    using const_iterator = GameCore::AI::TargetList::const_iterator;
    using PrioritizeUnitsFcn = void (GameCore::AI::Targets::*)();
    static const int ESTIMATE_NUMBER_TARGETS = 25;
    FAutoArchiveClassContainer<GameCore::AI::Targets> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_player;
    GameCore::AI::Targets::PrioritizeUnitsFcn m_prioritizeUnits;
    GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::TargetType>, &GameCore::Definitions::GetTargetTypeDefinitions, void> m_desiredTargets;
    FAutoVariable<int, GameCore::AI::Targets> m_releaseTurn;
    FAutoVariable<bool, GameCore::AI::Targets> m_newWarStarted;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Targets> m_priority;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    GameCore::Message::Handle m_plotVisibilitySignal;
    GameCore::Message::Handle m_cityDestroyedSignal;
    GameCore::Message::Handle m_playerDestroyedSignal;
    GameCore::Message::Handle m_playerMetSignal;
    GameCore::Message::Handle m_unitCapturedSignal;
    GameCore::Message::Handle m_unitKilledSignal;
    GameCore::Message::Handle m_unitCreatedSignal;
    GameCore::Message::Handle m_unitDamagedBySignal;
    GameCore::Message::Handle m_warStartedSignal;
    GameCore::Message::Handle m_playerIntroducedSignal;
    eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator> m_mapVisibility;
    eastl::map<unsigned int, GameCore::AI::ExplorationInfo, eastl::less<unsigned int>, eastl::allocator> m_mapAreaVisibility;
    FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets> m_targets;
    FAutoVariable<GameCore::AI::CivKnowledge, GameCore::AI::Targets> m_knowledgeBase;
    FAutoVariable<::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Targets> m_operationStartPoints;
public:
    // XP2 declaration 0x21a8720
    Targets();
    // XP2 declaration 0x21a8d50
    ~Targets() = default;
    // XP2 declaration 0x21a8e60
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x21a8f80
    bool IsInitialized() const;
    // XP2 declaration 0x21a8f90
    void Uninitialize();
    // XP2 declaration 0x21a9150
    void InitializePostLoad();
    // XP2 declaration 0x213c9c0
    int GetReleaseTurn() const;
    // XP2 declaration 0x21ab6f0
    GameCore::AI::CivKnowledge & EditKnowledgeBase();
    // XP2 declaration 0x21aa8a0
    const GameCore::AI::CivKnowledge & GetKnowledgeBase() const;
    // XP2 declaration 0x21ab700
    float GetRegionPercentRevealed(GameCore::IDType regionId) const;
    // XP2 declaration 0x21ab790
    float GetAreaPercentRevealed(GameCore::IDType areaId) const;
    // XP2 declaration 0x21ab820
    int NumNotVisibleTiles() const;
    // XP2 declaration 0x21ab8b0
    int NumUnrevealedTiles() const;
    // XP2 declaration 0x21a9160
    void CollectTargets();
    // XP2 declaration 0x21aa9b0
    void UpdateKnowledgeBase(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21aaeb0
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x21aaf20
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2171630
    const ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & GetOperationStartPoints() const;
    // XP2 declaration 0x20def40
    const GameCore::AI::TargetList & GetTargetList() const;
    // XP2 declaration 0x213cc70
    GameCore::AI::Targets::const_iterator begin() const;
    // XP2 declaration 0x213cc80
    GameCore::AI::Targets::const_iterator end() const;
    // XP2 declaration 0x213ce60
    static const char * TargetName(const GameCore::AI::AiTargetType & type);
private:
    Targets(const GameCore::AI::Targets &);
    GameCore::AI::Targets & operator=(const GameCore::AI::Targets &);
    // XP2 declaration 0x21aaf90
    void CityDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x21ab060
    void UnitCaptured(GameCore::AI::AiEvent aiEvent, GameCore::AI::GameModifierAnalysis * trigger);
    // XP2 declaration 0x21ab1a0
    void UnitKilled(const GameCore::Combat::Results & results);
    // XP2 declaration 0x21ab510
    void UnitCreated(GameCore::Unit::Instance * unit, GameCore::IDType cityId);
    // XP2 declaration 0x21ab5a0
    void WarStarted(GameCore::Player::Instance * a, GameCore::Player::Instance * b, GameCore::WarTypes war, bool bIsJointWar);
    // XP2 declaration 0x21ab630
    void RevealedPlot(const GameCore::Unit::Instance * unit, const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x21ab6b0
    void PlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes eReason);
    // XP2 declaration 0x21aa8b0
    void PrioritizeCivilianEscorts();
    // XP2 declaration 0x21a7d80
    void PrioritizeUnitsNearMyCities();
    // XP2 declaration 0x21a7c00
    void PrioritizeUnitsNearCamps();
    // XP2 declaration 0x21a8570
    void InitArchive();
    // XP2 declaration 0x21a7f20
    void InitializeSignals();
};

} // namespace GameCore::AI
