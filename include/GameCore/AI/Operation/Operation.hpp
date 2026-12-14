#pragma once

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
public:
    unsigned GetTreeControlId() const;
    unsigned GetTreeManagerId() const;
    const Simulation::PlotCoord & GetTargetPoint() const;
    const GameCore::PlayerTypes GetEnemyPlayer() const;
    const GameCore::AI::AiTargetType GetTargetType() const;
    int GetCombatStrength() const;
    // XP2 declaration 0x214ee60
    void SetIsEmergency(bool emergency);
    unsigned GetControlId() const;
    const GameCore::AI::Operation::OperationDef & GetOpDef() const;
    // XP2 declaration 0x214f330
    bool IsWarReady() const;
    // XP2 declaration 0x214f340
    // DWARF: GameCore::AI::Operation::Operation::const_iterator begin() const;
    xp2::Type<"GameCore::AI::Operation::Operation::const_iterator"> begin() const;
    // XP2 declaration 0x214f350
    // DWARF: GameCore::AI::Operation::Operation::const_iterator end() const;
    xp2::Type<"GameCore::AI::Operation::Operation::const_iterator"> end() const;
    void SetEnemyPlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x214f3c0
    void ForceReadiness();
    // DWARF: FAutoArchive & GetAutoArchive();
    ::FAutoArchive & GetAutoArchive();
private:
    void InitArchive();
public:
    // XP2 declaration 0x215c970
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x215d1a0
    static int InitializeDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list);
private:
    // XP2 declaration 0x215d1d0
    static void FillInList(GameCore::AI::Operation::OperationDefList & list);
public:
    // XP2 declaration 0x215d580
    static int ModifyDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list);
    // XP2 declaration 0x215d5b0
    GameCore::UnitTypes GetNeededUnit() const;
    // XP2 declaration 0x215d620
    bool MatchUnitsForFormation(int teamIndex, unsigned int combatTag, unsigned int civilianTag, unsigned int supportTag, unsigned int navalTag);
    // XP2 declaration 0x215dd70
    bool DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const;
private:
    // XP2 declaration 0x215de60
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
    // XP2 declaration 0x2162f10
    bool IsActive() const;
    // XP2 declaration 0x2162f60
    bool MeetsMinimumRequirements() const;
    bool IsReady() const;
    // XP2 declaration 0x2163060
    bool IsFullStrength() const;
    // XP2 declaration 0x21630f0
    bool IsFinished() const;
    void SwitchToBackupTarget();
    void SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval);
    bool IsTargetValid(bool checkForBlocked) const;
    // XP2 declaration 0x2163c80
    void ClearBackupTarget();
    // XP2 declaration 0x2163cf0
    void LogStatus() const;
    // XP2 declaration 0x2163db0
    // DWARF: bool ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, bool ongoingRecruitment, int range);
    bool ChooseForRecruiting(std::vector<GameCore::Unit::Instance *> & possibleUnits, bool ongoingRecruitment, int range);
    bool AssignToTeam(GameCore::Unit::Instance * unit, unsigned int teamNumber);
    // XP2 declaration 0x2164160
    void RemoveUnit(GameCore::Unit::Instance * unit);
    void SetControlId(unsigned id);
    // XP2 declaration 0x26d7620
    // DWARF: GameCore::AI::Operation::Operation::iterator begin();
    xp2::Type<"GameCore::AI::Operation::Operation::iterator"> begin();
    // XP2 declaration 0x26d7640
    // DWARF: GameCore::AI::Operation::Operation::iterator end();
    xp2::Type<"GameCore::AI::Operation::Operation::iterator"> end();
    // XP2 declaration 0x26e6170
    void ForceTargetSwitch();
    // XP2 declaration 0x2702c30
    bool IsEmergencyOperation() const;
    // XP2 declaration 0x2702c80
    bool HasBackupTarget() const;
    int GetTargetStrength() const;
    const GameCore::Player::Instance * GetOwner() const;
    // XP2 declaration 0x2702eb0
    void SetWarReady(bool ready);

    static const int AI_OPERATION_LOGGING = 1377008191;
    FAutoArchiveClassContainer<Operation> m_syncArchive{*this, "AI::Operation"};
    Player::Instance* m_player{};
    OperationDef m_opDefinition;
    unsigned m_controlId{UINT32_MAX};
    std::vector<OperationTeam> m_teams;
    OperationTarget m_target;
    Simulation::PlotCoord m_rallyPoint = Simulation::PlotCoord::Default();
    int m_blockedTurns{};
    OperationTarget m_backupTarget;
    bool m_forceTargetSwitch{};
    int m_opStrength{}, m_targetStrength{}, m_currentCombatStrength{};
    bool m_forceReady{}, m_warReady{}, m_isEmergency{};
    std::vector<CivKnowledge::ArmyUnitInfo> m_knownEnemies;
    std::vector<CityKnowledge> m_knownEnemyDistricts;
    unsigned m_treeControlId{UINT32_MAX}, m_treeManagerId{UINT32_MAX};
};

} // namespace GameCore::AI::Operation
