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

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI { class CivicAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CivicAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CivicAnalysis &);
}

namespace GameCore::AI {

class CivicAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CivicAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CivicAnalysis &);
    static const int ALLOWED_DEPTH = 3;
    const GameCore::Player::Instance * m_player;
    GameCore::CivicTypes m_civic;
    bool m_isOwned;
    bool m_isFavored;
    bool m_hasBoost;
    bool m_isRepeatable;
    GameCore::FixedPoint m_soloValue;
    GameCore::FixedPoint m_fullValue;
    int m_turnsToUnlock;
    GameCore::CivicTypes m_nextCivicNeeded;
    ::Types::Vector<GameCore::GovernmentTypes, ::Types::LinearAlloc::Default<1, 0> > m_unlockedGovts;
    ::Types::Vector<GameCore::PolicyTypes, ::Types::LinearAlloc::Default<1, 0> > m_unlockedPolicies;
public:
    // XP2 declaration 0x202a7e0
    CivicAnalysis();
    // XP2 declaration 0x202a850
    ~CivicAnalysis() = default;
    // XP2 declaration 0x20282c0
    void Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202a870
    void Execute(const uint32 nThreadID);
    // XP2 declaration 0x202acd0
    void CalculateFullValue(const ::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & civicAnalysis, bool isFavored);
    // XP2 declaration 0x2037960
    GameCore::CivicTypes GoalCivic() const;
    bool IsFavored() const;
    // XP2 declaration 0x2037920
    bool IsOwned() const;
    // XP2 declaration 0x203b700
    bool HasBoost() const;
    // XP2 declaration 0x2037950
    GameCore::CivicTypes NextCivicNeeded() const;
    // XP2 declaration 0x2037930
    int TurnsNeeded() const;
    // XP2 declaration 0x2053150
    GameCore::FixedPoint SoloValue() const;
    // XP2 declaration 0x2037970
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x20379b0
    void Increase(GameCore::FixedPoint value);
    // XP2 declaration 0x202a400
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::AI { class GreatWorkCollectionAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::GreatWorkCollectionAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::GreatWorkCollectionAnalysis &);
}

namespace GameCore::AI {

class GreatWorkCollectionAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::GreatWorkCollectionAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::GreatWorkCollectionAnalysis &);
    GameCore::Player::CityID m_homeCity;
    GameCore::BuildingTypes m_building;
    GameCore::GreatWorkObjectTypes m_collectionType;
    bool m_collectionComplete;
    GameCore::Player::CityID m_moveToCity;
    GameCore::BuildingTypes m_moveToBuilding;
    GameCore::Player::CityID m_moveFromCity;
    GameCore::GreatWorkListIndex m_neededGreatWork;
    int m_destinationSlot;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > m_ownedGreatWorks;
    ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > m_greatWorksInBuilding;
    bool m_isInvalid;
public:
    // XP2 declaration 0x202af40
    GreatWorkCollectionAnalysis();
    // XP2 declaration 0x202a540
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"

namespace GameCore::AI { class PolicyAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::PolicyAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::PolicyAnalysis &);
}

namespace GameCore::AI {

class PolicyAnalysis : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::PolicyAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::PolicyAnalysis &);
    GameCore::PolicyTypes m_policy;
    GameCore::GovernmentSlotTypes m_slotType;
    bool m_darkAgePolicy;
    bool m_goldenAgePolicy;
    int m_minEraChronology;
    int m_maxEraChronology;
    const GameCore::Player::Instance * m_player;
    GameCore::FixedPoint m_value;
public:
    // XP2 declaration 0x202afb0
    PolicyAnalysis();
    // XP2 declaration 0x20379e0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2028880
    void Initialize(GameCore::PolicyTypes policy, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202b010
    virtual void Execute(const uint32 threadId);
    // XP2 declaration 0x203bbf0
    GameCore::PolicyTypes Policy() const;
    // XP2 declaration 0x203bd40
    GameCore::GovernmentSlotTypes SlotType() const;
    // XP2 declaration 0x202a5f0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

namespace GameCore::AI { class ResolutionAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::ResolutionAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::ResolutionAnalysis &);
}

namespace GameCore::AI {

class ResolutionAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::ResolutionAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::ResolutionAnalysis &);
    GameCore::ResolutionTypes m_resolution;
    const GameCore::Player::Instance * m_player;
    GameCore::FixedPoint m_value;
    int m_bestOption;
    GameCore::FixedPoint m_optionOneValue;
    GameCore::FixedPoint m_optionTwoValue;
public:
    // XP2 declaration 0x202b270
    ResolutionAnalysis();
    // XP2 declaration 0x2037ab0
    GameCore::FixedPoint Value() const;
    // XP2 declaration 0x2037ad0
    int BestOption() const;
    // XP2 declaration 0x2028af0
    void Initialize(GameCore::ResolutionTypes resolution, const GameCore::Player::Instance * player);
    // XP2 declaration 0x202b2c0
    void Execute();
    GameCore::ResolutionTypes Resolution() const;
    // XP2 declaration 0x202a6a0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI { class RockBandAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::RockBandAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::RockBandAnalysis &);
}

namespace GameCore::AI {

class RockBandAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::RockBandAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::RockBandAnalysis &);
    GameCore::PlayerTypes m_player;
    GameCore::FixedPoint m_baseValue;
    GameCore::DistrictTypes m_district;
    GameCore::ImprovementTypes m_improvement;
    bool m_nationalPark;
    GameCore::PlotCoord m_location;
    GameCore::IDType m_bestUnit;
public:
    // XP2 declaration 0x202b410
    RockBandAnalysis();
    // XP2 declaration 0x203f050
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x203ef90
    GameCore::FixedPoint BaseValue() const;
    // XP2 declaration 0x203efb0
    GameCore::DistrictTypes District() const;
    // XP2 declaration 0x203eff0
    GameCore::ImprovementTypes Improvement() const;
    // XP2 declaration 0x203f020
    bool IsNationalPark() const;
    // XP2 declaration 0x203ef70
    GameCore::PlotCoord Location() const;
    // XP2 declaration 0x203f0a0
    GameCore::IDType & BestUnit();
    // XP2 declaration 0x213d040
    const GameCore::IDType & BestUnit() const;
    // XP2 declaration 0x202b440
    void Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark);
    // XP2 declaration 0x202a750
    AutoVariableString toString() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class CivicAnalysis; }

namespace GameCore::AI {

class CivicAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b490
    CivicAnalyzer();
    // XP2 declaration 0x202b4c0
    void Initialize(::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b4d0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2036270
    void ResetTurn();
    void SetUpdated();
    // XP2 declaration 0x203bd60
    bool IsUpdated() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class GreatWorkCollectionAnalysis; }

namespace GameCore::AI {

class GreatWorkAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::GreatWorkCollectionAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b520
    GreatWorkAnalyzer();
};

} // namespace GameCore::AI

namespace GameCore::AI { class PolicyAnalysis; }

namespace GameCore::AI {

class PolicyAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b550
    PolicyAnalyzer();
    // XP2 declaration 0x202b580
    void Initialize(::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b590
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2036280
    void ResetTurn();
    void SetUpdated();
    // XP2 declaration 0x1fe7220
    bool IsUpdated() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class ResolutionAnalysis; }

namespace GameCore::AI {

class ResolutionAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b600
    ResolutionAnalyzer();
    // XP2 declaration 0x202b630
    void Initialize(::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers);
    // XP2 declaration 0x202b640
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x2036290
    void ResetTurn();
    void SetUpdated();
    bool IsUpdated() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class RockBandAnalysis; }

namespace GameCore::AI {

class RockBandAnalyzer : public ::Platform::Job {
    ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > * m_analyzers;
    GameCore::PlayerTypes m_owner;
    bool m_isUpdated;
public:
    // XP2 declaration 0x202b690
    RockBandAnalyzer();
    // XP2 declaration 0x202b6c0
    void Initialize(::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & analyzers, GameCore::PlayerTypes owner);
    // XP2 declaration 0x202b6d0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x20362a0
    void ResetTurn();
    void SetUpdated();
    bool IsUpdated() const;
};

} // namespace GameCore::AI

namespace GameCore::AI { class CivicAnalysis; }
namespace GameCore::AI::Control { class Handle; }
namespace GameCore::AI { struct ModifierAnalyzer; }
namespace GameCore::AI { class PolicyAnalysis; }
namespace GameCore::AI { class ResolutionAnalysis; }
namespace GameCore::AI { class RockBandAnalysis; }
namespace GameCore::Congress { class Manager; }
namespace GameCore::Player { class Culture; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

namespace GameCore::AI { class CultureAi; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CultureAi &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CultureAi &);
}

namespace GameCore::AI {

class CultureAi {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CultureAi &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CultureAi &);
    static const int AI_GOVERNMENT_POLICIES = -1141586331;
    FAutoArchiveClassContainer<GameCore::AI::CultureAi> m_syncArchive;
    GameCore::ParentPtr<GameCore::Player::Instance> m_player;
    GameCore::Message::Handle m_turnActivatedSignal;
    GameCore::Message::Handle m_startTurnSignal;
    GameCore::Message::Handle m_offTurnSignal;
    GameCore::Message::Handle m_civicCompletedSignal;
    GameCore::Message::Handle m_policySlotsChangedSignal;
    GameCore::Message::Handle m_receivedContractSignal;
    GameCore::Message::Handle m_worldCongressResolutionVote;
    GameCore::Message::Handle m_worldCongressResolutionBid;
    GameCore::Message::Handle m_worldCongressChooseOption;
    GameCore::Message::Handle m_emergencyStarted;
    GameCore::Message::Handle m_emergencyEnded;
    FAutoVariable<bool, GameCore::AI::CultureAi> m_doneOffTurn;
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::CultureAi> m_priority;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredCivics;
    FAutoVariable<::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredPolicies;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredResolutions;
    FAutoVariable<::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_favoredDiscussions;
    FAutoVariable<::Types::Vector<GameCore::AI::Control::Handle, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_managedContracts;
    FAutoVariable<GameCore::AI::BoostManager, GameCore::AI::CultureAi> m_boostManager;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_congressPseudoYieldPreferences;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_pseudoYieldPreferences;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_bestSlotPolicyValues;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::AI::CultureAi> m_nationalParkSpots;
    FAutoVariable<int, GameCore::AI::CultureAi> m_numNaturalists;
    FAutoVariable<bool, GameCore::AI::CultureAi> m_mustChangePolicies;
    FAutoVariable<GameCore::AI::CultureAi_GreatWorks, GameCore::AI::CultureAi> m_greatWorkManager;
    GameCore::AI::CivicAnalyzer m_threadedCivicAnalyzer;
    GameCore::AI::PolicyAnalyzer m_threadedPolicyAnalyzer;
    GameCore::AI::ResolutionAnalyzer m_threadedResolutionAnalyzer;
    GameCore::AI::RockBandAnalyzer m_threadedRockbandAnalyzer;
    bool m_changingGovernment;
    FAutoVariable<::Types::Vector<GameCore::AI::CivicAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_civicAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::PolicyAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_policyAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::ResolutionAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_resolutionAnalyzers;
    FAutoVariable<::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_rockbandAnalyzers;
    FAutoVariable<::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::CultureAi> m_govtValues;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_civicModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_governmentModifiers;
    ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_policyModifiers;
public:
    // XP2 declaration 0x202bd40
    CultureAi();
    // XP2 declaration 0x202c820
    ~CultureAi();
    // XP2 declaration 0x202ce70
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x20310b0
    void InitializePostLoad();
    // XP2 declaration 0x2031100
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x202cc00
    void Uninitialize();
    // XP2 declaration 0x202cf40
    GameCore::Player::Culture & GetCulture();
    // XP2 declaration 0x202cf60
    const GameCore::Player::Culture & GetCulture() const;
    // XP2 declaration 0x202cf80
    int EstimatedTimeToResearch(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202b230
    GameCore::FixedPoint CivicValue(GameCore::CivicTypes civic) const;
    // XP2 declaration 0x202d070
    void IncreasePriority(GameCore::CivicTypes civic, GameCore::FixedPoint amount);
    // XP2 declaration 0x203b850
    bool HasAnalyzedCivicTree() const;
    // XP2 declaration 0x1fe50e0
    bool HasAnalyzedPolicyTree() const;
    // XP2 declaration 0x202d110
    GameCore::FixedPoint GetValueOfPolicy(GameCore::PolicyTypes policy) const;
    // XP2 declaration 0x21d5580
    GameCore::FixedPoint GetValueOfGovt(GameCore::GovernmentTypes govt) const;
    // XP2 declaration 0x202d150
    int GetBestParkSpot() const;
    // XP2 declaration 0x202d180
    int GetBestParkTourism() const;
    // XP2 declaration 0x21d65a0
    bool HasNaturalist() const;
    // XP2 declaration 0x202ef80
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x202d1d0
    GameCore::FixedPoint GetGreatWorkValue(GameCore::GreatWorkListIndex gw, bool fromMe) const;
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes) const;
    // XP2 declaration 0x21d5bc0
    GameCore::FixedPoint BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const;
    // XP2 declaration 0x2036770
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetCivicAnalyzers() const;
    // XP2 declaration 0x2036760
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetGovernmentAnalyzers() const;
    // XP2 declaration 0x2036750
    const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & GetPolicyAnalyzers() const;
    // XP2 declaration 0x213d030
    const ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & GetRockBandDestinations() const;
    // XP2 declaration 0x202d250
    void VoteForWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202de80
    void BidOnWorldCongressResolution(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x202e530
    void ChooseWorldCongressResolutionOptions(GameCore::Congress::Manager & congress);
    // XP2 declaration 0x210e430
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredResolutions();
    // XP2 declaration 0x2036970
    bool IsResolutionFavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x2036990
    bool IsResolutionDisfavored(GameCore::ResolutionTypes res) const;
    // XP2 declaration 0x210e4c0
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditFavoredDiscussions();
    // XP2 declaration 0x2038e10
    bool IsDiscussionFavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x2038e30
    bool IsDiscussionDisfavored(GameCore::DiscussionTypes res) const;
    // XP2 declaration 0x202ecb0
    void GetBestCivicsToResearch(uint numCivics, GameCore::FixedPoint minScore, ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & civics, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & scores) const;
private:
    CultureAi(const GameCore::AI::CultureAi &);
    GameCore::AI::CultureAi & operator=(const GameCore::AI::CultureAi &);
    // XP2 declaration 0x20292f0
    void InitArchive();
    // XP2 declaration 0x20293b0
    void InitializeLists();
    // XP2 declaration 0x2030810
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x20307c0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2031500
    void QueueNextCivic(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x20300c0
    void PurchaseAndSlotPolicies(GameCore::CivicTypes completedCivic);
    // XP2 declaration 0x2030df0
    void OnEmergencyStarts(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2030f50
    void OnEmergencyEnds(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int startingTurn);
    // XP2 declaration 0x2031270
    void LogPolicyScores();
};

} // namespace GameCore::AI

inline bool GameCore::AI::CivicAnalysis::IsOwned() const {
    return m_isOwned;
}
namespace GameCore::AI {
inline CivicAnalysis::CivicAnalysis()
    : m_player(nullptr), m_civic(static_cast<decltype(m_civic)>(-1)), m_isOwned(false),
    m_isFavored(false), m_hasBoost(false), m_isRepeatable(false), m_soloValue(0), m_fullValue(0),
    m_turnsToUnlock(-1), m_nextCivicNeeded(static_cast<decltype(m_nextCivicNeeded)>(-1)) {}
}
namespace GameCore::AI {
inline GameCore::CivicTypes CivicAnalysis::NextCivicNeeded() const { return m_nextCivicNeeded; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivicAnalysis::Value() const {
    return m_fullValue;
}
}
namespace GameCore::AI {
inline void CivicAnalysis::Increase(GameCore::FixedPoint value) {
    m_fullValue += value;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CivicAnalysis::SoloValue() const {
    return m_soloValue;
}
}

// Linux XP2 RVA 0x2037930
inline int GameCore::AI::CivicAnalysis::TurnsNeeded() const {
    return m_turnsToUnlock;
}

// Linux XP2 RVA 0x203b700
inline bool GameCore::AI::CivicAnalysis::HasBoost() const {
    return m_hasBoost;
}

// Linux XP2 RVA 0x2037960
inline GameCore::CivicTypes GameCore::AI::CivicAnalysis::GoalCivic() const { return m_civic; }

namespace GameCore::AI {
inline GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis()
    : m_building(static_cast<decltype(m_building)>(-1)), m_collectionType(static_cast<decltype(m_collectionType)>(-1)), m_collectionComplete(false), m_moveToBuilding(static_cast<decltype(m_moveToBuilding)>(-1)),
      m_neededGreatWork(static_cast<decltype(m_neededGreatWork)>(-1)), m_destinationSlot(-1), m_isInvalid(false) {}
}

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
namespace GameCore::AI {
inline PolicyAnalysis::PolicyAnalysis()
    : m_policy(static_cast<decltype(m_policy)>(-1)), m_darkAgePolicy(false), m_goldenAgePolicy(false),
      m_minEraChronology(-1), m_maxEraChronology(-1), m_player(nullptr), m_value(-1) {}
}
namespace GameCore::AI {
inline GameCore::PolicyTypes PolicyAnalysis::Policy() const { return m_policy; }
}
namespace GameCore::AI {
inline GameCore::GovernmentSlotTypes PolicyAnalysis::SlotType() const { return m_slotType; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint PolicyAnalysis::Value() const {
    return m_value;
}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

// Linux XP2 RVA 0x2037ab0
inline GameCore::FixedPoint GameCore::AI::ResolutionAnalysis::Value() const {
    return m_value;
}

// Linux XP2 RVA 0x2037ad0
inline int GameCore::AI::ResolutionAnalysis::BestOption() const {
    return m_bestOption;
}

namespace GameCore::AI {
inline ResolutionAnalysis::ResolutionAnalysis()
    : m_resolution(static_cast<decltype(m_resolution)>(-1)), m_player(nullptr), m_value(-1), m_bestOption(-1),
      m_optionOneValue(0), m_optionTwoValue(0) {}
}

inline bool GameCore::AI::RockBandAnalysis::IsNationalPark() const {
    return m_nationalPark;
}
namespace GameCore::AI {
inline RockBandAnalysis::RockBandAnalysis()
    : m_player(static_cast<decltype(m_player)>(-1)), m_baseValue(static_cast<decltype(m_baseValue)>(0)), m_district(static_cast<decltype(m_district)>(-1)), m_improvement(static_cast<decltype(m_improvement)>(-1)), m_nationalPark(false) {}
}

namespace GameCore::AI {
inline GameCore::PlotCoord RockBandAnalysis::Location() const { return m_location; }
}
namespace GameCore::AI {
inline GameCore::FixedPoint RockBandAnalysis::BaseValue() const {
    return m_baseValue;
}
}
namespace GameCore::AI {
inline GameCore::DistrictTypes RockBandAnalysis::District() const {
    return m_district;
}
}
namespace GameCore::AI {
inline GameCore::ImprovementTypes RockBandAnalysis::Improvement() const {
    return m_improvement;
}
}
namespace GameCore::AI {
inline GameCore::PlayerTypes RockBandAnalysis::Opponent() const {
    return m_player;
}
}
namespace GameCore::AI {
inline GameCore::IDType & RockBandAnalysis::BestUnit() {
    return m_bestUnit;
}
}
namespace GameCore::AI {
inline const GameCore::IDType & RockBandAnalysis::BestUnit() const {
    return m_bestUnit;
}
}

inline void GameCore::AI::CivicAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}
inline bool GameCore::AI::CivicAnalyzer::IsUpdated() const {
    return m_isUpdated;
}

inline bool GameCore::AI::PolicyAnalyzer::IsUpdated() const {
    return m_isUpdated;
}
inline void GameCore::AI::PolicyAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

inline void GameCore::AI::ResolutionAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

inline void GameCore::AI::RockBandAnalyzer::ResetTurn() {
    this->m_isUpdated = false;
}

namespace GameCore::AI {
inline bool CultureAi::HasAnalyzedCivicTree() const {
    return m_threadedCivicAnalyzer.IsUpdated();
}
}
namespace GameCore::AI {
inline bool CultureAi::HasAnalyzedPolicyTree() const {
    return m_threadedPolicyAnalyzer.IsUpdated() && m_doneOffTurn.get();
}
}
namespace GameCore::AI {
inline bool CultureAi::HasNaturalist() const {
    return m_numNaturalists.get() > 0;
}
}
inline const ::Types::Vector<GameCore::AI::RockBandAnalysis, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CultureAi::GetRockBandDestinations() const { return m_rockbandAnalyzers.get(); }
namespace GameCore::AI {
inline bool CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.get().at(static_cast<std::size_t>(res)) < 0;
}
}
namespace GameCore::AI {
inline bool CultureAi::IsResolutionFavored(GameCore::ResolutionTypes res) const {
    return m_favoredResolutions.get().at(static_cast<std::size_t>(res)) > 0;
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CultureAi::GetValueOfGovt(GameCore::GovernmentTypes govt) const {
    return m_govtValues.get()[static_cast<int>(govt)];
}
}
namespace GameCore::AI {
inline GameCore::FixedPoint CultureAi::BestPolicyValue(GameCore::GovernmentSlotTypes slotType) const {
    return m_bestSlotPolicyValues.get().at(static_cast<std::size_t>(slotType));
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
namespace GameCore::AI {
inline GameCore::Player::Culture & CultureAi::GetCulture() {
    return m_player->EditCulture();
}
}
namespace GameCore::AI {
inline bool CultureAi::IsDiscussionDisfavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.get().at(static_cast<std::size_t>(res)) < 0;
}
}
namespace GameCore::AI {
inline bool CultureAi::IsDiscussionFavored(GameCore::DiscussionTypes res) const {
    return m_favoredDiscussions.get().at(static_cast<std::size_t>(res)) > 0;
}
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2036750
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetPolicyAnalyzers() const {
    return m_policyModifiers;
}

// Linux XP2 RVA 0x2036760
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetGovernmentAnalyzers() const {
    return m_governmentModifiers;
}

// Linux XP2 RVA 0x2036770
inline const ::Types::Vector<::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::GetCivicAnalyzers() const {
    return m_civicModifiers;
}

// Linux XP2 RVA 0x210e430
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::EditFavoredResolutions() {
    return m_favoredResolutions.edit();
}

// Linux XP2 RVA 0x210e4c0
inline ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & CultureAi::EditFavoredDiscussions() {
    return m_favoredDiscussions.edit();
}

} // namespace GameCore::AI
