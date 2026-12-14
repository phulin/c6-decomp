#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/MilitaryDefense.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include <EASTL/fixed_vector.h>
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "RecycledIDContainer.hpp"
#include <deque>
#include <map>
#include <vector>

namespace GameCore {
// Scout use queries edit the native vector in place through Lists::Handler.
template<>
struct IndexListStorage<FixedPointT<8>, Definition::AiScoutUseCollection> {
    using type = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
};
}

namespace GameCore::AI {

// Keep operations stable across insertions and visit live slots in index order.
class ActiveOperations {
    using Slots = RecycledIDContainer<Operation::Operation>;
    friend class Military;
    std::map<unsigned, Operation::Operation> rows;
    std::deque<unsigned> free_slots;
    unsigned capacity{}, generation{};

public:
    ~ActiveOperations();
    const Operation::Operation* Find(unsigned id) const;
    unsigned Add(Operation::Operation** out);
    void Remove(unsigned id);
    void Clear();
    std::size_t size() const { return rows.size(); }
};

class Military {
    friend struct GameCore::Barbarian::Manager;
public:
    bool CanConstructUnits() const;
    // XP2 declaration 0x1fe4a80
    bool IsOnWarFooting() const;
    bool HasAnalyzedForces() const;
    // XP2 declaration 0x206df40
    int GetRegionalStrengthOf(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x208e930
    bool IsPreparingForWarWith(GameCore::PlayerTypes player) const;
    // DWARF: const RecycledIDContainer<GameCore::AI::Operation::Operation, 8, 16> & GetAllOperations() const;
    const ActiveOperations& GetAllOperations() const;
    using Preferences = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
    using Limits = ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>;
    Preferences& GetScoutUses();
    Limits& GetAllowedOperationTypes();
    const Operation::OperationDefList& allowedOperations() const { return m_allowedOperations; }
    const Limits& perWarLimits() const { return m_perWarOperationTypes; }
    FixedPointT<8> PseudoYieldBonus(GameCore::PseudoYieldTypes yield) const;
private:
    void InitializeLists(const GameCore::Player::Instance * player);
    void InitArchive();
public:
    Military();
    std::vector<FixedPointT<8>>& pseudoYieldPreferences() { return m_pseudoYieldPreferences; }
    void bind(Player::Instance& owner);
    bool boundTo(const Player::Instance& player) const { return m_player == &player; }
    // Supplied definitions must outlive their evaluators.
    Operation::OperationEvaluator& addEvaluator(const Operation::OperationDef&, PlayerTypes enemy = PlayerTypes{-1});
    const FAutoArchive& archive() const { return m_syncArchive; }
    ~Military();
    Operation::Operation& install(unsigned id, Player::Instance& owner);
    void Initialize(GameCore::Player::Instance * player);
    void Uninitialize();
    GameCore::AI::Operation::Operation * StartMilitaryOperation(unsigned int opHash, Simulation::PlotCoord target, bool allowInvalidStart);
    // XP2 declaration 0x2147d40
    GameCore::AI::Operation::Operation * StartMilitaryOperation(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2147e70
    GameCore::AI::Operation::Operation * StartEmergencyOperation(unsigned int operationTypeHash, const String::Basic & targetType, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    bool HasActiveOperationAgainst(GameCore::PlayerTypes player, bool mustBeReady, GameCore::PlotCoord location, int range) const;
    const GameCore::AI::Operation::Operation * GetOperation(unsigned id) const;
    GameCore::AI::Operation::Operation * EditOperation(unsigned id);
    // XP2 declaration 0x2148490
    bool IsActivelyTargeting(const GameCore::PlotCoord & location) const;
    // XP2 declaration 0x2148540
    void EndOperationsAgainst(GameCore::PlayerTypes player);
    // XP2 declaration 0x2148600
    void EndNonwarOperations();
    void EndOperation(unsigned id);
    FixedPointT<8> GetOperationAdvantage(FixedPointT<8> multiplier, const GameCore::Player::Instance * enemy, FixedPointT<8> enemyStrength) const;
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
    static ::FAutoArchive * CreateOperation(::FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x214d200
    // DWARF: static bool DestroyOperation(FAutoArchiveHeader & destroyArchive);
    static bool DestroyOperation(::FAutoArchiveHeader & destroyArchive);
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x21d6320
    GameCore::TechTypes GetDesiredTech() const;
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetLevyCosts() const;
    const std::vector<FixedPointT<8>> & GetLevyCosts() const;
    // DWARF: const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & GetLevyValues() const;
    const std::vector<FixedPointT<8>> & GetLevyValues() const;
    void AllowUnitConstruction(bool allow);
private:
    static const int AI_MILITARY = -1383754548;
    static const int AI_OPERATION_EVAL = 1424274763;
    static const int OBSOLETE_ALLOWED_NUM_OPERATIONS = 5;
    ::FAutoArchiveClassContainer<GameCore::AI::Military> m_syncArchive{*this, "AI::Military"};  // 0x0
    GameCore::Player::Instance* m_player{};  // 0x98
    Control::ControlPriority m_priority{2};  // 0xa0
    GameCore::Message::Handle m_turnActivateSignal;  // 0xb8
    GameCore::Message::Handle m_startNewTurnSignal;  // 0xc8
    GameCore::Message::Handle m_offturnProcessingSignal;  // 0xd8
    GameCore::Message::Handle m_playerDiedSignal;  // 0xe8
    GameCore::Message::Handle m_cityConqueredSignal;  // 0xf8
    GameCore::Message::Handle m_connectionSignal;  // 0x108
    GameCore::Message::Handle m_disconnectionSignal;  // 0x118
    bool m_doneOffTurn{};  // 0x128
    Operation::OperationDefList m_allowedOperations;  // 0x130
    Limits m_allowedOperationTypes{};  // 0x148
    Limits m_perWarOperationTypes{};  // 0x170
    Limits m_currentOperationTypes{};  // 0x198
    ActiveOperations m_activeOperations;  // 0x1c0
    std::vector<Operation::OperationEvaluator> m_opEvaluators;  // 0x208
    int m_regionalCombatStrength{};  // 0x220
    int m_regionalEnemyStrength{};  // 0x238
    int m_regionalOtherStrength{};  // 0x250
    bool m_onWarFooting{};  // 0x268
    std::vector<int> m_turnsCitiesTaken{};  // 0x280
    eastl::fixed_vector<int, 64> m_regionalMilitaryStrength{};  // 0x2a8
    Preferences m_defaultUnitPreferences{};  // 0x3e0
    std::vector<FixedPointT<8>> m_modifiedUnitPreferences{};  // 0x408
    std::vector<FixedPointT<8>> m_pseudoYieldPreferences{};  // 0x430
    IndexList<FixedPointT<8>, Definition::AiScoutUseCollection,
              &Definitions::GetAiScoutUseDefinitions, void> m_scoutUsePreferences;  // 0x458
    ::FixedPointT<8> m_genericUnitPreference{};  // 0x488
    int m_desiredNumExplorers{};  // 0x4a0
    int m_desiredNumNavalExplorers{1};  // 0x4b8
    int m_currentExplorers{};  // 0x4d0
    int m_currentNavalExplorers{};  // 0x4e8
    std::vector<FixedPointT<8>> m_levyMilitaryCost{};  // 0x500
    std::vector<FixedPointT<8>> m_levyMilitaryValue{};  // 0x528
    std::vector<GameCore::AI::MilitaryDefense> m_civDefense;  // 0x550
    bool m_allowUnitConstruction{true};  // 0x568
    eastl::fixed_vector<bool, 64> m_prepareForWarWith{};  // 0x580
    eastl::fixed_vector<bool, 64> m_playerRivals{};  // 0x5f8
    TechTypes m_mostDesiredTech{-1};  // 0x670
};

} // namespace GameCore::AI
