#pragma once

#include "Serialization/MilitaryStream.hpp"

#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/CityKnowledge.hpp"

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include <vector>

namespace GameCore::AI::Operation {

class Operation {
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Operation&);
    unsigned& editControlId();
    GameCore::PlotCoord& editRallyPoint();
    bool& editForceTargetSwitch();
public:
    using Teams = ::Types::Vector<OperationTeam, ::Types::LinearAlloc::Default<1, 0>>;
    using iterator = Teams::iterator;
    using const_iterator = Teams::const_iterator;

    unsigned GetTreeControlId() const;
    unsigned GetTreeManagerId() const;
    const Simulation::PlotCoord & GetTargetPoint() const;
    const GameCore::PlayerTypes GetEnemyPlayer() const;
    const GameCore::AI::AiTargetType GetTargetType() const;
    int GetCombatStrength() const;
    void SetIsEmergency(bool emergency);
    unsigned GetControlId() const;
    const GameCore::AI::Operation::OperationDef & GetOpDef() const;
    bool IsWarReady() const;
    // DWARF: GameCore::AI::Operation::Operation::const_iterator begin() const;
    const_iterator begin() const;
    // DWARF: GameCore::AI::Operation::Operation::const_iterator end() const;
    const_iterator end() const;
    void SetEnemyPlayer(GameCore::PlayerTypes player);
    void ForceReadiness();
    // DWARF: FAutoArchive & GetAutoArchive();
    ::FAutoArchive & GetAutoArchive();
private:
    void InitArchive();
public:
    // XP2 declaration 0x215c970
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    static int InitializeDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list);
private:
    static void FillInList(GameCore::AI::Operation::OperationDefList & list);
public:
    static int ModifyDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list);
    GameCore::UnitTypes GetNeededUnit() const;
    bool MatchUnitsForFormation(int teamIndex, unsigned int combatTag, unsigned int civilianTag, unsigned int supportTag, unsigned int navalTag);
    bool DoesUnitNeedFormation(unsigned unit, unsigned& partner, GameCore::PlotCoord & location) const;
private:
    // DWARF: static void SyncTeamDefs(FAutoVariableBase * teams);
    static void SyncTeamDefs(::FAutoVariableBase * teams);
public:
    void InitializeTeamDefs();
    Operation();
    ~Operation();
    void Uninitialize();
    bool Initialize(GameCore::Player::Instance * player, unsigned id, const GameCore::AI::Operation::OperationDef & def, GameCore::PlayerTypes enemy, const Simulation::PlotCoord & target, const Simulation::PlotCoord & rally);
    void SetTargetAndRallyPoints(const Simulation::PlotCoord & target, const Simulation::PlotCoord & rally);
    void UpdateEnemyInfo();
    void UpdateUnits(bool lockTeamUnits, bool clearNewUnits);
    bool IsActive() const;
    bool MeetsMinimumRequirements() const;
    bool IsReady() const;
    bool IsFullStrength() const;
    bool IsFinished() const;
    void SwitchToBackupTarget();
    void SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval);
    bool IsTargetValid(bool checkForBlocked) const;
    void ClearBackupTarget();
    // XP2 declaration 0x2163cf0
    void LogStatus() const;
    bool ChooseForRecruiting(std::vector<GameCore::Unit::Instance *> & possibleUnits, bool ongoingRecruitment, int range);
    bool AssignToTeam(GameCore::Unit::Instance * unit, unsigned int teamNumber);
    void RemoveUnit(GameCore::Unit::Instance * unit);
    void SetControlId(unsigned id);
    // DWARF: GameCore::AI::Operation::Operation::iterator begin();
    iterator begin();
    // DWARF: GameCore::AI::Operation::Operation::iterator end();
    iterator end();
    void ForceTargetSwitch();
    bool IsEmergencyOperation() const;
    bool HasBackupTarget() const;
    int GetTargetStrength() const;
    const GameCore::Player::Instance * GetOwner() const;
    void SetWarReady(bool ready);

    static const int AI_OPERATION_LOGGING = 1377008191;
    FAutoArchiveClassContainer<Operation> m_syncArchive;
    Player::Instance* m_player{};
private:
    FAutoVariable<OperationDef, Operation> m_opDefinition{"m_opDefinition", m_syncArchive};
    FAutoVariable<unsigned, Operation> m_controlId{"m_controlId", m_syncArchive, UINT32_MAX};
    FAutoVariable<Teams, Operation> m_teams{"m_teams", m_syncArchive};
    FAutoVariable<OperationTarget, Operation> m_target{"m_target", m_syncArchive};
    FAutoVariable<GameCore::PlotCoord, Operation> m_rallyPoint{"m_rallyPoint", m_syncArchive, GameCore::PlotCoord::Default()};
    FAutoVariable<int, Operation> m_blockedTurns{"m_blockedTurns", m_syncArchive, 0};
    FAutoVariable<OperationTarget, Operation> m_backupTarget{"m_backupTarget", m_syncArchive};
    FAutoVariable<bool, Operation> m_forceTargetSwitch{"m_forceTargetSwitch", m_syncArchive, false};
    FAutoVariable<int, Operation> m_opStrength{"m_opStrength", m_syncArchive, 0};
    FAutoVariable<int, Operation> m_targetStrength{"m_targetStrength", m_syncArchive, 0};
    FAutoVariable<int, Operation> m_currentCombatStrength{"m_currentCombatStrength", m_syncArchive, 0};
    FAutoVariable<bool, Operation> m_forceReady{"m_forceReady", m_syncArchive, false};
    FAutoVariable<bool, Operation> m_warReady{"m_warReady", m_syncArchive, false};
    FAutoVariable<bool, Operation> m_isEmergency{"m_isEmergency", m_syncArchive, false};
public:
    CivKnowledge::ArmyInfo m_knownEnemies;
    CivKnowledge::CityKnowledgeList m_knownEnemyDistricts;
private:
    FAutoVariable<unsigned, Operation> m_treeControlId{"m_treeControlId", m_syncArchive, UINT32_MAX};
    FAutoVariable<unsigned, Operation> m_treeManagerId{"m_treeManagerId", m_syncArchive, UINT32_MAX};

public:
    // Simulator access to the registered state.
    OperationDef& editOpDefinition();
    const Teams& teams() const;
    Teams& editTeams();
    const OperationTarget& target() const;
    OperationTarget& editTarget();
    const GameCore::PlotCoord& rallyPoint() const;
    int blockedTurns() const;
    int& editBlockedTurns();
    const OperationTarget& backupTarget() const;
    OperationTarget& editBackupTarget();
    bool forceTargetSwitch() const;
    int& editOpStrength();
    int& editTargetStrength();
    int currentCombatStrength() const;
    int& editCurrentCombatStrength();
    bool forceReady() const;
    bool& editForceReady();
    unsigned& editTreeControlId();
    unsigned& editTreeManagerId();
};

} // namespace GameCore::AI::Operation
