#pragma once

#include "Libraries.hpp"

class FAutoArchive;
namespace GameCore::AI { class BeliefAnalysis; }
namespace GameCore::AI { struct CityReligionAnalysis; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/BeliefAnalysisJob.hpp"
#include "GameCore/AI/Control/ControlPriority.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/IReligious.hpp"
#include "GameCore/AI/OffTurnProcessingStatus.hpp"
#include "GameCore/AI/ShouldContinueFunction.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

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
    virtual ~Religious() = default;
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
