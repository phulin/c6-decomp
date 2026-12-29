#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::AI {

struct AiTarget {
    GameCore::AI::AiTargetType TargetType;
    GameCore::PlotCoord Location;
    GameCore::Player::ComponentID TargetId;
    int TargetRange;
    int TargetPriority;
    bool RefreshLocation;
    bool RefreshPriority;
    bool IsCurrentlyVisible;
    // XP2 declaration 0x21a86f0
    AiTarget();
};

} // namespace GameCore::AI

namespace GameCore::AI { struct AiTarget; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

using AiTargetList = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

struct ExplorationInfo {
    uint NumCells;
    uint CellsRevealed;
    uint CellsVisible;
    // XP2 declaration 0x21ac7e0
    ExplorationInfo(uint cells = 0);
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::AI { struct AiTarget; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class TargetList; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::TargetList &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::TargetList &);
}

namespace GameCore::AI {

class TargetList {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::TargetList &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::TargetList &);
    using AiTargets = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >::iterator;
public:
    using const_iterator = ::Types::Vector<GameCore::AI::AiTarget, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
private:
    GameCore::AI::TargetList::AiTargets m_targets;
public:
    // XP2 declaration 0x21a8c80
    TargetList();
    // XP2 declaration 0x21a8ce0
    TargetList(GameCore::AI::TargetList && rhs);
    // XP2 declaration 0x21a8d30
    GameCore::AI::TargetList & operator=(GameCore::AI::TargetList && rhs);
    TargetList(const GameCore::AI::TargetList &);
    // XP2 declaration 0x21ad8c0
    GameCore::AI::TargetList & operator=(const GameCore::AI::TargetList & rhs);
    // XP2 declaration 0x21a8ca0
    // XP2 declaration 0x21a8cc0
    virtual ~TargetList();
    // XP2 declaration 0x21acb30
    GameCore::AI::TargetList::iterator begin();
    // XP2 declaration 0x20e2eb0
    GameCore::AI::TargetList::const_iterator begin() const;
    // XP2 declaration 0x21acb40
    GameCore::AI::TargetList::iterator end();
    // XP2 declaration 0x20e2ec0
    GameCore::AI::TargetList::const_iterator end() const;
    // XP2 declaration 0x20def50
    unsigned int size() const;
    // XP2 declaration 0x21ac5f0
    void reserve(uint elements);
    // XP2 declaration 0x21ac690
    void clear();
    // XP2 declaration 0x21ac990
    void push_back(GameCore::AI::AiTarget & target);
    void push_back(GameCore::AI::AiTarget &&);
    // XP2 declaration 0x26f4a90
    const GameCore::AI::AiTarget & operator[](unsigned int i) const;
    // XP2 declaration 0x21a8680
    AutoVariableString toString() const;
    // XP2 declaration 0x20cd560
    // XP2 declaration 0x213c1f0
    // XP2 declaration 0x219e860
    // XP2 declaration 0x219f040
    // XP2 declaration 0x26de430
    // XP2 declaration 0x26e94a0
    // XP2 declaration 0x26e9ca0
    // XP2 declaration 0x26e9d50
    // XP2 declaration 0x26f1cb0
    // XP2 declaration 0x26f1d60
    // XP2 declaration 0x26f1e20
    // XP2 declaration 0x26f1ee0
    // XP2 declaration 0x26f1fc0
    // XP2 declaration 0x26f5430
    // XP2 declaration 0x26f6200
    // XP2 declaration 0x294cb10
    template<class MethodT0>
    GameCore::AI::TargetList Filter(MethodT0 func) const;
};

} // namespace GameCore::AI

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

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetTargetTypeDefinitions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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
    ~Targets();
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

inline AiTarget::AiTarget()
    : TargetType(AiTargetType::NO_AI_TARGET), TargetRange(0), TargetPriority(0),
      RefreshLocation(false), RefreshPriority(false), IsCurrentlyVisible(true) {}
}

namespace GameCore::AI {
inline ExplorationInfo::ExplorationInfo(uint cells) {
    NumCells = cells;
    CellsRevealed = 0;
    CellsVisible = 0;
}
}

namespace GameCore::AI {
inline TargetList::iterator TargetList::begin() { return m_targets.begin(); }
}
namespace GameCore::AI {
inline TargetList::iterator TargetList::end() { return m_targets.end(); }
}
namespace GameCore::AI {
inline TargetList::const_iterator TargetList::begin() const { return m_targets.begin(); }
}
namespace GameCore::AI {
inline TargetList::const_iterator TargetList::end() const { return m_targets.end(); }
}
namespace GameCore::AI {
inline unsigned int TargetList::size() const {
    return unsigned(m_targets.size());
}
}
namespace GameCore::AI {
inline void TargetList::reserve(uint elements) {
    m_targets.reserve(elements);
}
}
namespace GameCore::AI {
inline void TargetList::clear() {
    m_targets.clear();
}
}
namespace GameCore::AI {
inline void TargetList::push_back(GameCore::AI::AiTarget & target) {
    m_targets.push_back(target);
}
}
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::AI {
inline TargetList::TargetList(GameCore::AI::TargetList && rhs) {
    *this = std::move(rhs);
}
}

namespace GameCore::AI {
inline GameCore::AI::TargetList & TargetList::operator=(const GameCore::AI::TargetList & rhs) {
    m_targets.operator=(rhs.m_targets);
    return *this;
}
}

#include <utility>

namespace GameCore::AI {

template<class Predicate>
TargetList TargetList::Filter(Predicate func) const {
    TargetList result;
    result.m_targets.reserve(size());
    for (auto candidate : *this) {
        if (func(candidate)) result.m_targets.push_back(std::move(candidate));
    }
    return result;
}

// Linux XP2 RVA 0x26f4a90
inline const GameCore::AI::AiTarget & TargetList::operator[](unsigned int i) const {
    return m_targets[i];
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
inline int GameCore::AI::Targets::GetReleaseTurn() const { return m_releaseTurn.get(); }
inline const ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::Targets::GetOperationStartPoints() const { return m_operationStartPoints.get(); }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"

namespace GameCore::AI {
inline const char * Targets::TargetName(const GameCore::AI::AiTargetType & type) {
    return Definitions::GetTargetTypeDefinitions().At(unsigned(type))->GetTargetType();
}
}

// Linux XP2 RVA 0x20def40
inline const GameCore::AI::TargetList& GameCore::AI::Targets::GetTargetList() const {
    return m_targets.get();
}

namespace GameCore::AI {

// Linux XP2 RVA 0x213cc70
inline Targets::const_iterator Targets::begin() const {
    return m_targets.get().begin();
}

// Linux XP2 RVA 0x213cc80
inline Targets::const_iterator Targets::end() const {
    return m_targets.get().end();
}

} // namespace GameCore::AI
