#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI { class TechTreeAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::TechTreeAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::TechTreeAnalysis &);
}

namespace GameCore::AI {

class TechTreeAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::TechTreeAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::TechTreeAnalysis &);
    static const int MAX_UNITS_PER_TECH = 3;
    static const int MAX_BUILDINGS_PER_TECH = 5;
    GameCore::TechTypes m_tech;
    GameCore::TechTypes m_nextTech;
    const GameCore::Player::Instance * m_player;
    static const int ALLOWED_DEPTH = 3;
    GameCore::FixedPoint m_value;
    GameCore::FixedPoint m_fullValue;
    bool m_hasTech;
    bool m_hasBoost;
    bool m_isLeaf;
    bool m_isRepeatable;
    int m_turnsToResearch;
    ::Types::Vector<GameCore::UnitTypes, ::Types::LinearAlloc::Default<1, 0> > m_units;
    ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > m_buildings;
public:
    // XP2 declaration 0x2184100
    TechTreeAnalysis();
    // XP2 declaration 0x2184170
    ~TechTreeAnalysis() = default;
    // XP2 declaration 0x2184190
    void Initialize(GameCore::TechTypes tech, const GameCore::Player::Instance & player);
    // XP2 declaration 0x21843a0
    void Reset();
    // XP2 declaration 0x21843d0
    void Evaluate();
    // XP2 declaration 0x218a000
    void Increase(GameCore::FixedPoint amount);
    // XP2 declaration 0x2184770
    void CalculateFullValue(const ::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & techAnalysis, bool isFavored);
    // XP2 declaration 0x2189f60
    bool HasTech() const;
    // XP2 declaration 0x2189dc0
    bool HasBoost() const;
    // XP2 declaration 0x218a5f0
    bool IsLeaf() const;
    // XP2 declaration 0x2189d00
    GameCore::TechTypes GoalTech() const;
    // XP2 declaration 0x2189d70
    GameCore::TechTypes NextTech() const;
    // XP2 declaration 0x2189db0
    int GetNumTurns() const;
    // XP2 declaration 0x2189fb0
    int GetNumUnits() const;
    // XP2 declaration 0x2189fc0
    GameCore::UnitTypes GetUnit(int i) const;
    // XP2 declaration 0x2190b00
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2189d20
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2184070
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class TechTreeAnalysis; }

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI {

class TechAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x21849d0
    TechAnalyzer();
    // XP2 declaration 0x2184a00
    void Initialize(::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x2184a10
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2191740
    void ResetTurn();
    // XP2 declaration 0x218a3f0
    void SetUpdated();
    // XP2 declaration 0x1fe7210
    bool IsUpdated() const;
};

} // namespace GameCore::AI

namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::AI { class TechTreeAnalysis; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/GetTechnologyDefinitions.hpp"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class Research; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Research &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Research &);
}

namespace GameCore::AI {

class Research {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Research &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Research &);
    static const int NUM_TECH_CONTRACTS = 15;
    static const uint AI_TECH_RESEARCH = 2757883973;
    FAutoArchiveClassContainer<GameCore::AI::Research> m_syncArchive;
    bool m_Initialized;
    GameCore::Player::Instance * m_pPlayer;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Research> m_priority;
    GameCore::Message::Handle m_techAddedSignal;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_turnDeactivatedSignal;
    GameCore::Message::Handle m_startNewTurnSignal;
    GameCore::Message::Handle m_offTurnProcessingSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_getEfficiencySignal;
    FAutoVariable<bool, GameCore::AI::Research> m_doneOffTurn;
    GameCore::AI::TechAnalyzer m_treeAnalyzer;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_managedContracts;
    FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::Research> m_boostManager;
    FAutoVariable<::Types::Vector<GameCore::AI::TechTreeAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_treeAnalysis;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Research> m_turnsToResearchUnit;
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Research> m_researchTarget;
    FAutoVariable<GameCore::IndexList<bool, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>, &GameCore::Definitions::GetTechnologyDefinitions, void>, GameCore::AI::Research> m_favoredTechs;
    FAutoVariable<int, GameCore::AI::Research> m_turnsRemainingOnCurrentResearch;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_techModifiers;
public:
    // XP2 declaration 0x2184a60
    Research();
    // XP2 declaration 0x2184fa0
    ~Research();
    // XP2 declaration 0x2185090
    bool Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x21871b0
    void InitializePostLoad();
    // XP2 declaration 0x2187200
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2185920
    bool IsInitialized() const;
    // XP2 declaration 0x2185930
    void Uninitialize();
    // XP2 declaration 0x2186b40
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2186b50
    void OnResearchCompleted(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186d70
    GameCore::TechTypes GetCurrentResearch() const;
    GameCore::TechTypes GetResearchTarget() const;
    // XP2 declaration 0x2186d90
    void SetResearchTarget(GameCore::TechTypes tech);
    // XP2 declaration 0x2186db0
    bool HasTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2186dd0
    GameCore::TechTypes GetBestResearchAgreementTech(GameCore::PlayerTypes partner) const;
    const int * GetUnitResearchTimes() const;
    // XP2 declaration 0x2186f60
    int EstimatedTurnsToResearch(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187000
    GameCore::FixedPoint TechValue(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2187060
    void IncreasePriority(GameCore::TechTypes tech, GameCore::FixedPoint amount);
    // XP2 declaration 0x1fe50b0
    bool HasAnalyzedTechTree() const;
    // XP2 declaration 0x2187040
    bool HasTechBoostFor(GameCore::TechTypes tech) const;
    // XP2 declaration 0x210ce40
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredTechs();
    // XP2 declaration 0x2187100
    void AddFavoredTech(GameCore::TechTypes tech, bool favored);
    // XP2 declaration 0x21d6250
    bool IsFavoredTech(GameCore::TechTypes tech) const;
    // XP2 declaration 0x2185a70
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2186670
    void DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x2189660
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetTechModifierAnalyzers() const;
    // XP2 declaration 0x21867e0
    void GetBestTechsToResearch(uint numTechs, GameCore::FixedPoint minScore, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & techs, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
private:
    // XP2 declaration 0x21851b0
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2186110
    void QueueNextTech(GameCore::TechTypes completedTech);
    // XP2 declaration 0x2186aa0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x2186f00
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2186af0
    void AnalyzeMilitaryTech();
    // XP2 declaration 0x21866c0
    void UpdateTreeSearchInfo();
    // XP2 declaration 0x2186410
    void LogTechScores();
    // XP2 declaration 0x2185100
    void InitArchive();
    // XP2 declaration 0x2183e40
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x2183d20
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
inline bool GameCore::AI::TechTreeAnalysis::HasTech() const {
    return m_hasTech;
}
inline bool GameCore::AI::TechTreeAnalysis::IsLeaf() const {
    return m_isLeaf;
}
namespace GameCore::AI {
inline GameCore::FixedPoint TechTreeAnalysis::Value() const {
    return m_fullValue;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint TechTreeAnalysis::SoloValue() const {
    return m_value;
}
}
namespace GameCore::AI {
inline TechTreeAnalysis::TechTreeAnalysis()
    : m_tech(static_cast<decltype(m_tech)>(-1)), m_nextTech(static_cast<decltype(m_nextTech)>(-1)), m_player(nullptr),
      m_value(0), m_fullValue(0), m_hasTech(false), m_hasBoost(false),
      m_turnsToResearch(-1) {}
}
namespace GameCore::AI {
inline GameCore::TechTypes TechTreeAnalysis::NextTech() const { return m_nextTech; }
}
namespace GameCore::AI {
inline int TechTreeAnalysis::GetNumUnits() const { return static_cast<int>(m_units.size()); }
}
namespace GameCore::AI {
inline GameCore::UnitTypes TechTreeAnalysis::GetUnit(int i) const { return m_units[i]; }
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2189db0
inline int TechTreeAnalysis::GetNumTurns() const {
    return m_turnsToResearch;
}

// Linux XP2 RVA 0x2189dc0
inline bool TechTreeAnalysis::HasBoost() const {
    return m_hasBoost;
}

// Linux XP2 RVA 0x2189d00
inline GameCore::TechTypes TechTreeAnalysis::GoalTech() const { return m_tech; }

// Linux XP2 RVA 0x218a000
inline void TechTreeAnalysis::Increase(GameCore::FixedPoint amount) {
    if (!m_hasTech) m_fullValue += amount;
}

} // namespace GameCore::AI

inline bool GameCore::AI::TechAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::TechAnalyzer::SetUpdated() {
    this->m_isUpdated = true;
}
inline void GameCore::AI::TechAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {
inline bool Research::HasAnalyzedTechTree() const {
    return m_treeAnalyzer.IsUpdated() && m_doneOffTurn.get();
}
}
namespace GameCore::AI {
inline bool Research::IsFavoredTech(GameCore::TechTypes tech) const {
    return m_favoredTechs.get()[static_cast<int>(tech)];
}
}
namespace GameCore::AI {
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & Research::GetTechModifierAnalyzers() const {
    return m_techModifiers;
}
}
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x210ce40
inline ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & Research::EditFavoredTechs() {
    return m_favoredTechs.edit().edit();
}

} // namespace GameCore::AI
