#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Military
namespace GameCore::AI {
class Military {
public:
    // XP2 declaration 0x2146900
    Military();
    // XP2 declaration 0x2147540
    ~Military();
    // XP2 declaration 0x2147700
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x214d2b0
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x2147880
    void Uninitialize();
    // XP2 declaration 0x2147a50
    GameCore::AI::Operation::Operation * StartMilitaryOperation(uint opHash, GameCore::PlotCoord target, bool allowInvalidStart);
    // XP2 declaration 0x2147d40
    GameCore::AI::Operation::Operation * StartMilitaryOperation(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2147e70
    GameCore::AI::Operation::Operation * StartEmergencyOperation(uint operationTypeHash, const String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2148410
    const GameCore::AI::Operation::Operation * GetOperation(GameCore::IDType id) const;
    // XP2 declaration 0x2148450
    GameCore::AI::Operation::Operation * EditOperation(GameCore::IDType id);
    // XP2 declaration 0x2148300
    bool HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const;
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
    // XP2 declaration 0x2127f10
    GameCore::FixedPoint PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
    // XP2 declaration 0x210f9d0
    Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetScoutUses();
    // XP2 declaration 0x2148990
    bool NeedsMoreMilitary() const;
    // XP2 declaration 0x1fe4a80
    bool IsOnWarFooting() const;
    // XP2 declaration 0x21d6320
    GameCore::TechTypes GetDesiredTech() const;
    // XP2 declaration 0x206df40
    int GetRegionalStrengthOf(GameCore::PlayerTypes player) const;
    // No separate body
    int GetCurrentNumberExplorers() const;
    // No separate body
    int GetDesiredNumberExplorers() const;
    // XP2 declaration 0x206da10
    bool HasAnalyzedForces() const;
    // XP2 declaration 0x2702c10
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetLevyCosts() const;
    // XP2 declaration 0x2702c20
    const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetLevyValues() const;
    // XP2 declaration 0x21490f0
    void WarUpdateOps();
    // XP2 declaration 0x21143c0
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & GetAllowedOperationTypes();
    // XP2 declaration 0x214c670
    GameCore::AI::Operation::Operation * GetOperationForTree(GameCore::IDType treeId);
    // XP2 declaration 0x208e970
    const RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16> & GetAllOperations() const;
    // XP2 declaration 0x2149d00
    void DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation);
    // XP2 declaration 0x214c710
    void PrepareForWarWith(GameCore::PlayerTypes player, bool prepare);
    // XP2 declaration 0x208e930
    bool IsPreparingForWarWith(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x214c780
    bool HasOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, int unitRange, GameCore::AI::Operation::OPERATION_POINTS position) const;
    // XP2 declaration 0x2c9ff00
    void AllowUnitConstruction(bool allow);
    // XP2 declaration 0x1fe2650
    bool CanConstructUnits() const;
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
    static FAutoArchive * CreateOperation(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x214d200
    static bool DestroyOperation(FAutoArchiveHeader & destroyArchive);
private:
    static const int AI_MILITARY = -1383754548;
    static const int AI_OPERATION_EVAL = 1424274763;
    // XP2 declaration 0x2146360
    void InitArchive();
    // XP2 declaration 0x2145be0
    void InitializeLists(const GameCore::Player::Instance * player);
    // XP2 declaration 0x214a100
    GameCore::AI::OffTurnProcessingStatus UpdateOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue);
    // XP2 declaration 0x214a360
    void AnalyzeForces();
    // XP2 declaration 0x214bcd0
    void AnalyzeExplorers();
    // XP2 declaration 0x214b9a0
    void AnalyzeDefenses();
    // XP2 declaration 0x21489c0
    void EvaluateNewOps();
    // XP2 declaration 0x2148ff0
    void OnPlayerConnectionChanged(GameCore::PlayerTypes player);
    // XP2 declaration 0x21490a0
    void OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city);
    // XP2 declaration 0x2149190
    void UpdateOps();
    // XP2 declaration 0x2149ac0
    void UpgradeUnits();
    static const int OBSOLETE_ALLOWED_NUM_OPERATIONS = 5;
    using OperationContainer = RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16>;
    using OpEvalList = Types::Vector<GameCore::AI::Operation::OperationEvaluator, Types::LinearAlloc::Default<1, 0> >;
    FAutoArchiveClassContainer<GameCore::AI::Military> m_syncArchive;  // offset 0x0
    GameCore::Player::Instance * m_player;  // offset 0x98
    FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Military> m_priority;  // offset 0xa0
    GameCore::Message::Handle m_turnActivateSignal;  // offset 0xb8
    GameCore::Message::Handle m_startNewTurnSignal;  // offset 0xc8
    GameCore::Message::Handle m_offturnProcessingSignal;  // offset 0xd8
    GameCore::Message::Handle m_playerDiedSignal;  // offset 0xe8
    GameCore::Message::Handle m_cityConqueredSignal;  // offset 0xf8
    GameCore::Message::Handle m_connectionSignal;  // offset 0x108
    GameCore::Message::Handle m_disconnectionSignal;  // offset 0x118
    bool m_doneOffTurn;  // offset 0x128
    GameCore::AI::Operation::OperationDefList m_allowedOperations;  // offset 0x130
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_allowedOperationTypes;  // offset 0x148
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_perWarOperationTypes;  // offset 0x170
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_currentOperationTypes;  // offset 0x198
    GameCore::AI::Military::OperationContainer m_activeOperations;  // offset 0x1c0
    GameCore::AI::Military::OpEvalList m_opEvaluators;  // offset 0x208
    FAutoVariable<int, GameCore::AI::Military> m_regionalCombatStrength;  // offset 0x220
    FAutoVariable<int, GameCore::AI::Military> m_regionalEnemyStrength;  // offset 0x238
    FAutoVariable<int, GameCore::AI::Military> m_regionalOtherStrength;  // offset 0x250
    FAutoVariable<bool, GameCore::AI::Military> m_onWarFooting;  // offset 0x268
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_turnsCitiesTaken;  // offset 0x280
    FAutoVariable<Types::Vector<int, Types::LinearAlloc::DefaultInline<int, 64, 1, 0> >, GameCore::AI::Military> m_regionalMilitaryStrength;  // offset 0x2a8
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_defaultUnitPreferences;  // offset 0x3e0
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_modifiedUnitPreferences;  // offset 0x408
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_pseudoYieldPreferences;  // offset 0x430
    FAutoVariable<GameCore::IndexList<FixedPointT<8>, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::AiScoutUse>, &GameCore::Definitions::GetAiScoutUseDefinitions, void>, GameCore::AI::Military> m_scoutUsePreferences;  // offset 0x458
    FAutoVariable<FixedPointT<8>, GameCore::AI::Military> m_genericUnitPreference;  // offset 0x488
    FAutoVariable<int, GameCore::AI::Military> m_desiredNumExplorers;  // offset 0x4a0
    FAutoVariable<int, GameCore::AI::Military> m_desiredNumNavalExplorers;  // offset 0x4b8
    FAutoVariable<int, GameCore::AI::Military> m_currentExplorers;  // offset 0x4d0
    FAutoVariable<int, GameCore::AI::Military> m_currentNavalExplorers;  // offset 0x4e8
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_levyMilitaryCost;  // offset 0x500
    FAutoVariable<Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Military> m_levyMilitaryValue;  // offset 0x528
    Types::Vector<GameCore::AI::MilitaryDefense, Types::LinearAlloc::Default<1, 0> > m_civDefense;  // offset 0x550
    FAutoVariable<bool, GameCore::AI::Military> m_allowUnitConstruction;  // offset 0x568
    FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64, 1, 0> >, GameCore::AI::Military> m_prepareForWarWith;  // offset 0x580
    FAutoVariable<Types::Vector<bool, Types::LinearAlloc::DefaultInline<bool, 64, 1, 0> >, GameCore::AI::Military> m_playerRivals;  // offset 0x5f8
    FAutoVariable<GameCore::TechTypes, GameCore::AI::Military> m_mostDesiredTech;  // offset 0x670
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MilitaryDefense
namespace GameCore::AI {
class MilitaryDefense : public Platform::Job {
public:
    // XP2 declaration 0x2146480
    MilitaryDefense();
    // XP2 declaration 0x21464e0
    MilitaryDefense(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146560
    GameCore::AI::MilitaryDefense & operator=(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146610
    // XP2 declaration 0x2146640
    virtual ~MilitaryDefense();  // virtual slot 0
private:
    enum class DefenseType : int { INVALID = 0, CITY = 1, CHOKE = 2, NUM_TYPES = 3, };
public:
    // XP2 declaration 0x2146660
    void Initialize(const GameCore::City::Instance * city);
    // XP2 declaration 0x21466a0
    void Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion);
    // XP2 declaration 0x214f290
    void SetNeededDefenders(int num);
    // XP2 declaration 0x2159a50
    bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    // XP2 declaration 0x2159a60
    GameCore::IDType GetId() const;
    // XP2 declaration 0x21466c0
    virtual void Execute(const uint threadId);  // virtual slot 2
private:
    struct Assignment;
    const GameCore::Player::Instance * m_player;  // offset 0x28
    GameCore::AI::MilitaryDefense::DefenseType m_type;  // offset 0x30
    GameCore::IDType m_subject;  // offset 0x34
    int m_desiredNumUnits;  // offset 0x38
    int m_currentNumUnits;  // offset 0x3c
    Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1, 0> > m_assignments;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::MilitaryDefense::Assignment
namespace GameCore::AI {
struct MilitaryDefense::Assignment {
public:
    // XP2 declaration 0x214fd80
    Assignment(GameCore::AI::MilitaryDefense::Assignment &&);
    GameCore::PlotCoord Location;  // offset 0x0
    GameCore::IDType AssignedUnit;  // offset 0x8
    // XP2 declaration 0x214fe20
    Assignment();
};
}
#endif // XP2 scaffold
