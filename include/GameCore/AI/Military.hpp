#pragma once

#include "c6/auto_archive.hpp"
#include "c6/auto_variable.hpp"
#include "c6/fixed_point.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class Military {
public:
    // XP2 declaration 0x1fe2650
    bool CanConstructUnits() const;
    // XP2 declaration 0x1fe4a80
    bool IsOnWarFooting() const;
    // XP2 declaration 0x206da10
    bool HasAnalyzedForces() const;
    // XP2 declaration 0x206df40
    int GetRegionalStrengthOf(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x208e930
    bool IsPreparingForWarWith(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x208e970
    // DWARF: const RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16> & GetAllOperations() const;
    const xp2::Type<"RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16>"> & GetAllOperations() const;
    // XP2 declaration 0x210f9d0
    // DWARF: Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetScoutUses();
    xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & GetScoutUses();
    // XP2 declaration 0x21143c0
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetAllowedOperationTypes();
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & GetAllowedOperationTypes();
    // XP2 declaration 0x2127f10
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
private:
    // XP2 declaration 0x2145be0
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2146360
    void InitArchive();
public:
    // XP2 declaration 0x2146900
    Military();
    // XP2 declaration 0x2147540
    ~Military();
    // XP2 declaration 0x2147700
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x2147880
    void Uninitialize();
    // XP2 declaration 0x2147a50
    GameCore::AI::Operation::Operation * StartMilitaryOperation(unsigned int opHash, GameCore::PlotCoord target, bool allowInvalidStart);
    // XP2 declaration 0x2147d40
    GameCore::AI::Operation::Operation * StartMilitaryOperation(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2147e70
    GameCore::AI::Operation::Operation * StartEmergencyOperation(unsigned int operationTypeHash, const String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2148300
    bool HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const;
    // XP2 declaration 0x2148410
    const GameCore::AI::Operation::Operation * GetOperation(GameCore::IDType id) const;
    // XP2 declaration 0x2148450
    GameCore::AI::Operation::Operation * EditOperation(GameCore::IDType id);
    // XP2 declaration 0x2148490
    bool IsActivelyTargeting(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x2148540
    void EndOperationsAgainst(GameCore::PlayerTypes player);
    // XP2 declaration 0x2148600
    void EndNonwarOperations();
    // XP2 declaration 0x21486f0
    void EndOperation(GameCore::IDType id);
    // XP2 declaration 0x2148770
    GameCore::FixedPoint GetOperationAdvantage(GameCore::FixedPoint multiplier, const GameCore::Player::Instance * enemy, GameCore::FixedPoint enemyStrength) const;
    // XP2 declaration 0x2148880
    GameCore::FixedPoint GetUnitPreference(GameCore::UnitPromotionClassTypes unitClass) const;
    // XP2 declaration 0x2148990
    bool NeedsMoreMilitary() const;
private:
    // XP2 declaration 0x21489c0
    void EvaluateNewOps();
    // XP2 declaration 0x2148ff0
    void OnPlayerConnectionChanged(GameCore::PlayerTypes player);
    // XP2 declaration 0x21490a0
    void OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
public:
    // XP2 declaration 0x21490f0
    void WarUpdateOps();
private:
    // XP2 declaration 0x2149190
    void UpdateOps();
    // XP2 declaration 0x2149ac0
    void UpgradeUnits();
public:
    // XP2 declaration 0x2149d00
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
private:
    // XP2 declaration 0x214a100
    GameCore::AI::OffTurnProcessingStatus UpdateOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x214a360
    void AnalyzeForces();
    // XP2 declaration 0x214b9a0
    void AnalyzeDefenses();
    // XP2 declaration 0x214bcd0
    void AnalyzeExplorers();
public:
    // XP2 declaration 0x214c670
    GameCore::AI::Operation::Operation * GetOperationForTree(GameCore::IDType treeId);
    // XP2 declaration 0x214c710
    void PrepareForWarWith(GameCore::PlayerTypes player, bool prepare);
    // XP2 declaration 0x214c780
    bool HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, int unitRange, GameCore::AI::Operation::OPERATION_POINTS position) const;
    // XP2 declaration 0x214c940
    void SetRival(GameCore::PlayerTypes rival);
    // XP2 declaration 0x214c970
    GameCore::IDType StartScriptedOperationWithTargetAndRally(const char * operationName, GameCore::PlayerTypes enemy, int targetPlotIndex, int rallyPlotIndex);
    // XP2 declaration 0x214cd10
    GameCore::IDType StartScriptedOperation(const char * operationName, GameCore::PlayerTypes enemy);
    // XP2 declaration 0x214ce70
    void SetScriptedTargetAndRally(GameCore::IDType operationId, int targetPlotIndex, int rallyPlotIndex);
    // XP2 declaration 0x214d0e0
    void SetScriptedOperationReady(GameCore::IDType operationId);
    // XP2 declaration 0x214d100
    void AddUnitToScriptedOperation(GameCore::IDType operationId, GameCore::IDType unitId);
    // XP2 declaration 0x214d150
    void ScriptForceUpdateTargets();
    // XP2 declaration 0x214d170
    // DWARF: static FAutoArchive * CreateOperation(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static ::c6::FAutoArchive * CreateOperation(::c6::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x214d200
    // DWARF: static bool DestroyOperation(FAutoArchiveHeader & destroyArchive);
    static bool DestroyOperation(::c6::FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x214d2b0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21d6320
    GameCore::TechTypes GetDesiredTech() const;
    // XP2 declaration 0x2702c10
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetLevyCosts() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & GetLevyCosts() const;
    // XP2 declaration 0x2702c20
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetLevyValues() const;
    const xp2::Type<"Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >"> & GetLevyValues() const;
    // XP2 declaration 0x2c9ff00
    void AllowUnitConstruction(bool allow);
private:
    xp2::Type<"const int"> AI_MILITARY;
    xp2::Type<"const int"> AI_OPERATION_EVAL;
    xp2::Type<"const int"> OBSOLETE_ALLOWED_NUM_OPERATIONS;
    ::c6::FAutoArchiveClassContainer<GameCore::AI::Military> m_syncArchive{*this, "AI::Military"};  // 0x0
    GameCore::Player::Instance * m_player;  // 0x98
    ::c6::FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military> m_priority;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_turnActivateSignal;  // 0xb8
    xp2::Type<"GameCore::Message::Handle"> m_startNewTurnSignal;  // 0xc8
    xp2::Type<"GameCore::Message::Handle"> m_offturnProcessingSignal;  // 0xd8
    xp2::Type<"GameCore::Message::Handle"> m_playerDiedSignal;  // 0xe8
    xp2::Type<"GameCore::Message::Handle"> m_cityConqueredSignal;  // 0xf8
    xp2::Type<"GameCore::Message::Handle"> m_connectionSignal;  // 0x108
    xp2::Type<"GameCore::Message::Handle"> m_disconnectionSignal;  // 0x118
    bool m_doneOffTurn;  // 0x128
    GameCore::AI::Operation::OperationDefList m_allowedOperations;  // 0x130
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_allowedOperationTypes;  // 0x148
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_perWarOperationTypes;  // 0x170
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_currentOperationTypes;  // 0x198
    xp2::Type<"GameCore::AI::Military::OperationContainer"> m_activeOperations;  // 0x1c0
    xp2::Type<"GameCore::AI::Military::OpEvalList"> m_opEvaluators;  // 0x208
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_regionalCombatStrength;  // 0x220
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_regionalEnemyStrength;  // 0x238
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_regionalOtherStrength;  // 0x250
    ::c6::FAutoVariable<bool, GameCore::AI::Military> m_onWarFooting;  // 0x268
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_turnsCitiesTaken;  // 0x280
    xp2::Type<"FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::AI::Military>"> m_regionalMilitaryStrength;  // 0x2a8
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_defaultUnitPreferences;  // 0x3e0
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_modifiedUnitPreferences;  // 0x408
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_pseudoYieldPreferences;  // 0x430
    xp2::Type<"FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military>"> m_scoutUsePreferences;  // 0x458
    ::c6::FAutoVariable<::c6::FixedPointT<8>, GameCore::AI::Military> m_genericUnitPreference;  // 0x488
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_desiredNumExplorers;  // 0x4a0
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_desiredNumNavalExplorers;  // 0x4b8
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_currentExplorers;  // 0x4d0
    ::c6::FAutoVariable<int, GameCore::AI::Military> m_currentNavalExplorers;  // 0x4e8
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_levyMilitaryCost;  // 0x500
    xp2::Type<"FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military>"> m_levyMilitaryValue;  // 0x528
    xp2::Type<"Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1, 0> >"> m_civDefense;  // 0x550
    ::c6::FAutoVariable<bool, GameCore::AI::Military> m_allowUnitConstruction;  // 0x568
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64, 1, 0> >, GameCore::AI::Military>"> m_prepareForWarWith;  // 0x580
    xp2::Type<"FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64, 1, 0> >, GameCore::AI::Military>"> m_playerRivals;  // 0x5f8
    ::c6::FAutoVariable<GameCore::TechTypes, GameCore::AI::Military> m_mostDesiredTech;  // 0x670
};

} // namespace GameCore::AI
