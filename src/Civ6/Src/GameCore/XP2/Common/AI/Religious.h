#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI { class BeliefAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::BeliefAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::BeliefAnalysis &);
}

namespace GameCore::AI {

class BeliefAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::BeliefAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::BeliefAnalysis &);
    const GameCore::Player::Instance * m_player;
    GameCore::BeliefTypes m_belief;
    GameCore::BeliefClassTypes m_beliefClass;
    bool m_isTaken;
    GameCore::FixedPoint m_expectedBonusValue;
    ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > m_modAnalyzers;
public:
    // XP2 declaration 0x2172130
    BeliefAnalysis();
    BeliefAnalysis(const GameCore::AI::BeliefAnalysis &);
    // XP2 declaration 0x2172170
    BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs);
    // XP2 declaration 0x217a9e0
    GameCore::AI::BeliefAnalysis & operator=(const GameCore::AI::BeliefAnalysis & rhs);
    GameCore::AI::BeliefAnalysis & operator=(GameCore::AI::BeliefAnalysis &&);
    // XP2 declaration 0x2171790
    void Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player);
    // XP2 declaration 0x2172270
    void Execute(const uint32 threadId);
    // XP2 declaration 0x2179f00
    GameCore::BeliefTypes GetBelief() const;
    // XP2 declaration 0x217a5b0
    GameCore::BeliefClassTypes GetBeliefClass() const;
    // XP2 declaration 0x2179f20
    GameCore::FixedPoint GetBonus() const;
    // XP2 declaration 0x2179f10
    bool IsTaken() const;
    // XP2 declaration 0x2171f70
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class BeliefAnalysis; }

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

namespace GameCore::AI {

class BeliefAnalysisJob : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_evaluations;
    bool m_isUpdated;
public:
    // XP2 declaration 0x21723e0
    BeliefAnalysisJob();
    // XP2 declaration 0x2172410
    void Initialize(::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> > & evaluations);
    // XP2 declaration 0x2172420
    virtual void Execute(const uint32 threadId);
    // XP2 declaration 0x21813e0
    void ResetTurn();
    bool IsUpdated() const;
    virtual ~BeliefAnalysisJob();
    BeliefAnalysisJob(const BeliefAnalysisJob&) = default;
    BeliefAnalysisJob(BeliefAnalysisJob&&) = default;
    BeliefAnalysisJob& operator=(const BeliefAnalysisJob&) = default;
    BeliefAnalysisJob& operator=(BeliefAnalysisJob&&) = default;
};

// Linux XP2 RVA 0x217a5d0
 inline BeliefAnalysisJob::~BeliefAnalysisJob() = default;

} // namespace GameCore::AI

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::AI {

struct CityReligionAnalysis {
    GameCore::Player::CityID CityId;
    GameCore::PlotCoord Location;
    GameCore::PlotCoord ReachableLocation;
    GameCore::FixedPoint ConversionScore;
    GameCore::FixedPoint StrengthNeededForMajority;
    bool AlreadyConverted;
    GameCore::FixedPoint CommittedConversionScore;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > AssignedUnits;
    // XP2 declaration 0x2172040
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class FAutoArchive;
namespace GameCore::AI { class BeliefAnalysis; }
namespace GameCore::AI { struct CityReligionAnalysis; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiInterfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::AI { class Religious; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Religious &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Religious &);
}

namespace GameCore::AI {

class Religious : public GameCore::AI::IReligious {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Religious &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Religious &);
    static const int AI_RELIGIOUS_LOGGING = 597622461;
    FAutoArchiveClassContainer<GameCore::AI::Religious> m_syncArchive;
    GameCore::Player::Instance * m_player;
    FAutoVariable<bool, GameCore::AI::Religious> m_isInitialized;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious> m_priority;
    FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious> m_favoredReligion;
    FAutoVariable<bool, GameCore::AI::Religious> m_mustFoundPantheon;
    FAutoVariable<bool, GameCore::AI::Religious> m_isReligionComplete;
    FAutoVariable<bool, GameCore::AI::Religious> m_onlyConvertOwnCities;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious> m_yieldPriorityBoost;
    FAutoVariable<::Types::Vector<GameCore::AI::BeliefAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious> m_beliefAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious> m_managedContracts;
    FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious> m_religiousUnitContract;
    FAutoVariable<::Types::Vector<GameCore::AI::CityReligionAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious> m_conversionInfo;
    GameCore::AI::BeliefAnalysisJob m_jobAnalyzer;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_doTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_religionCreatedSignal;
    GameCore::Message::Handle m_religiousBeliefAddedSignal;
    GameCore::Message::Handle m_religionFoundedSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_getEfficiencySignal;
    bool m_doneOffTurn;
public:
    // XP2 declaration 0x2172470
    Religious();
    // XP2 declaration 0x2172b00
    // XP2 declaration 0x2172c20
    virtual ~Religious();
    // XP2 declaration 0x2171d60
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2173190
    void InitializePostLoad();
    // XP2 declaration 0x2171ea0
    void InitializeBeliefAnalyzers();
    // XP2 declaration 0x21731e0
    void Uninitialize();
    // XP2 declaration 0x2b624c0
    void ChoosePantheon();
    // XP2 declaration 0x21733a0
    GameCore::BeliefTypes ChoosePantheonBelief() const;
    // XP2 declaration 0x21734a0
    bool TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2173700
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x21738a0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2173990
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2173ee0
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
    // XP2 declaration 0x21d6410
    bool IsReligionComplete() const;
    // XP2 declaration 0x20ddec0
    GameCore::ReligionTypes GetFavoredReligion() const;
    // XP2 declaration 0x2127fa0
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2ca03e0
    void SetFavoredReligion(GameCore::ReligionTypes rel);
    // XP2 declaration 0x21738b0
    GameCore::PlotCoord GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const;
    // XP2 declaration 0x2183460
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x21761c0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
private:
    // XP2 declaration 0x2172c40
    void InitializeArchive();
    // XP2 declaration 0x2172cb0
    void InitializeSignals();
    // XP2 declaration 0x2174cc0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x21758a0
    void CalculateMissionaryMoves();
    // XP2 declaration 0x2174670
    void OnReligionCreated();
    // XP2 declaration 0x2174a00
    void OnReligiousBeliefAdded();
    // XP2 declaration 0x2174c80
    void OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion);
    // XP2 declaration 0x2174bb0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2174c30
    bool ClaimedHeroes(GameCore::UnitTypes unit);
    // XP2 declaration 0x21760c0
    void LogBeliefAnalyzers();
    // XP2 declaration 0x2175d90
    void PurchaseGreatPeople();
};

} // namespace GameCore::AI

inline bool GameCore::AI::BeliefAnalysis::IsTaken() const {
    return m_isTaken;
}
namespace GameCore::AI {
inline BeliefAnalysis::BeliefAnalysis()
    : m_player(nullptr), m_belief(static_cast<decltype(m_belief)>(-1)), m_beliefClass(static_cast<decltype(m_beliefClass)>(-1)), m_isTaken(false), m_expectedBonusValue(static_cast<decltype(m_expectedBonusValue)>(-1)) {}
}
namespace GameCore::AI {
inline GameCore::BeliefTypes BeliefAnalysis::GetBelief() const { return m_belief; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint BeliefAnalysis::GetBonus() const {
    return m_expectedBonusValue;
}
}
namespace GameCore::AI {
inline GameCore::BeliefClassTypes BeliefAnalysis::GetBeliefClass() const {
    return m_beliefClass;
}
}
namespace GameCore::AI {
inline GameCore::AI::BeliefAnalysis & BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) = default;
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

inline void GameCore::AI::BeliefAnalysisJob::ResetTurn() {
    this->m_isUpdated = false;
}

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
namespace GameCore::AI {
inline GameCore::FixedPoint Religious::YieldBonus(GameCore::YieldTypes yield) const {
    return m_yieldPriorityBoost.get()[static_cast<int>(yield)];
}
}

namespace GameCore::AI {
inline FAutoArchive & Religious::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI {
inline void Religious::ChoosePantheon() {
    m_mustFoundPantheon = true;
}
}
inline bool GameCore::AI::Religious::IsReligionComplete() const { return m_isReligionComplete.get(); }
inline GameCore::ReligionTypes GameCore::AI::Religious::GetFavoredReligion() const { return m_favoredReligion.get(); }

namespace GameCore::AI {
inline void Religious::SetFavoredReligion(GameCore::ReligionTypes rel) {
    m_favoredReligion = rel;
}
}
