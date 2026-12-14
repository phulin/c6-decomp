#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/AI/IReligious.hpp"

namespace xp2::GameCore::AI {

class Religious : public GameCore::AI::IReligious {
public:
    // XP2 declaration 0x20ddec0
    GameCore::ReligionTypes GetFavoredReligion() const;
    // XP2 declaration 0x2127fa0
    GameCore::FixedPoint YieldBonus(GameCore::YieldTypes yield) const;
    // XP2 declaration 0x2171d60
    bool Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2171ea0
    void InitializeBeliefAnalyzers();
    // XP2 declaration 0x2172470
    Religious();
    // XP2 declaration 0x2172b00
    // XP2 declaration 0x2172c20
    virtual ~Religious();
private:
    // XP2 declaration 0x2172c40
    void InitializeArchive();
    // XP2 declaration 0x2172cb0
    void InitializeSignals();
public:
    // XP2 declaration 0x2173190
    void InitializePostLoad();
    // XP2 declaration 0x21731e0
    void Uninitialize();
    // XP2 declaration 0x21733a0
    GameCore::BeliefTypes ChoosePantheonBelief() const;
    // XP2 declaration 0x21734a0
    bool TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation);
    // XP2 declaration 0x2173700
    bool TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x21738a0
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x21738b0
    GameCore::PlotCoord GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const;
    // XP2 declaration 0x2173990
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x2173ee0
    bool DoTurn(GameCore::AI::Control::ControlPriority priority);
private:
    // XP2 declaration 0x2174670
    void OnReligionCreated();
    // XP2 declaration 0x2174a00
    void OnReligiousBeliefAdded();
    // XP2 declaration 0x2174bb0
    bool ReceiveContract(GameCore::AI::Control::Handle & contract);
    // XP2 declaration 0x2174c30
    bool ClaimedHeroes(GameCore::UnitTypes unit);
    // XP2 declaration 0x2174c80
    void OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion);
    // XP2 declaration 0x2174cc0
    GameCore::AI::OffTurnProcessingStatus DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x21758a0
    void CalculateMissionaryMoves();
    // XP2 declaration 0x2175d90
    void PurchaseGreatPeople();
    // XP2 declaration 0x21760c0
    void LogBeliefAnalyzers();
public:
    // XP2 declaration 0x21761c0
    void PostAutoArchiveCreate(GameCore::Player::Instance * owner);
    // XP2 declaration 0x2183460
    // DWARF: FAutoArchive & GetAutoArchive();
    xp2::Type<"FAutoArchive"> & GetAutoArchive();
    // XP2 declaration 0x21d6410
    bool IsReligionComplete() const;
    // XP2 declaration 0x2ca03e0
    void SetFavoredReligion(GameCore::ReligionTypes rel);
private:
    xp2::Type<"const int"> AI_RELIGIOUS_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::Religious>"> m_syncArchive;  // 0x8
    GameCore::Player::Instance * m_player;  // 0xa0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Religious>"> m_isInitialized;  // 0xa8
    xp2::Type<"FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>"> m_priority;  // 0xc0
    xp2::Type<"FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>"> m_favoredReligion;  // 0xd8
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Religious>"> m_mustFoundPantheon;  // 0xf0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Religious>"> m_isReligionComplete;  // 0x108
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Religious>"> m_onlyConvertOwnCities;  // 0x120
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious>"> m_yieldPriorityBoost;  // 0x138
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious>"> m_beliefAnalyzers;  // 0x160
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious>"> m_managedContracts;  // 0x188
    xp2::Type<"FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>"> m_religiousUnitContract;  // 0x1b0
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Religious>"> m_conversionInfo;  // 0x1d0
    xp2::Type<"GameCore::AI::BeliefAnalysisJob"> m_jobAnalyzer;  // 0x1f8
    xp2::Type<"GameCore::Message::Handle"> m_startTurnSignal;  // 0x230
    xp2::Type<"GameCore::Message::Handle"> m_turnActivatedSignal;  // 0x240
    xp2::Type<"GameCore::Message::Handle"> m_doTurnSignal;  // 0x250
    xp2::Type<"GameCore::Message::Handle"> m_offTurnSignal;  // 0x260
    xp2::Type<"GameCore::Message::Handle"> m_religionCreatedSignal;  // 0x270
    xp2::Type<"GameCore::Message::Handle"> m_religiousBeliefAddedSignal;  // 0x280
    xp2::Type<"GameCore::Message::Handle"> m_religionFoundedSignal;  // 0x290
    xp2::Type<"GameCore::Message::Handle"> m_receivedContractSignal;  // 0x2a0
    xp2::Type<"GameCore::Message::Handle"> m_getEfficiencySignal;  // 0x2b0
    bool m_doneOffTurn;  // 0x2c0
};

} // namespace xp2::GameCore::AI
