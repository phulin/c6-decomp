#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::Operation {

class Operation {
public:
    // XP2 declaration 0x1fccea0
    GameCore::IDType GetTreeControlId() const;
    // XP2 declaration 0x1fcceb0
    GameCore::IDType GetTreeManagerId() const;
    // XP2 declaration 0x206dfc0
    const GameCore::PlotCoord & GetTargetPoint() const;
    // XP2 declaration 0x208e9c0
    const GameCore::PlayerTypes GetEnemyPlayer() const;
    // XP2 declaration 0x208e9d0
    const GameCore::AI::AiTargetType GetTargetType() const;
    // XP2 declaration 0x214ee50
    int GetCombatStrength() const;
    // XP2 declaration 0x214ee60
    void SetIsEmergency(bool emergency);
    // XP2 declaration 0x214eef0
    GameCore::IDType GetControlId() const;
    // XP2 declaration 0x214ef60
    const GameCore::AI::Operation::OperationDef & GetOpDef() const;
    // XP2 declaration 0x214f330
    bool IsWarReady() const;
    // XP2 declaration 0x214f340
    // DWARF: GameCore::AI::Operation::Operation::const_iterator begin() const;
    xp2::Type<"GameCore::AI::Operation::Operation::const_iterator"> begin() const;
    // XP2 declaration 0x214f350
    // DWARF: GameCore::AI::Operation::Operation::const_iterator end() const;
    xp2::Type<"GameCore::AI::Operation::Operation::const_iterator"> end() const;
    // XP2 declaration 0x214f3a0
    void SetEnemyPlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x214f3c0
    void ForceReadiness();
    // XP2 declaration 0x214f610
    // DWARF: FAutoArchive & GetAutoArchive();
    xp2::Type<"FAutoArchive"> & GetAutoArchive();
private:
    // XP2 declaration 0x215c8c0
    void InitArchive();
public:
    // XP2 declaration 0x215c970
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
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
    static void SyncTeamDefs(xp2::Type<"FAutoVariableBase"> * teams);
public:
    // XP2 declaration 0x215dec0
    void InitializeTeamDefs();
    // XP2 declaration 0x21618e0
    Operation();
    // XP2 declaration 0x2162060
    ~Operation();
    // XP2 declaration 0x2162240
    void Uninitialize();
    // XP2 declaration 0x2162370
    bool Initialize(GameCore::Player::Instance * player, GameCore::IDType id, const GameCore::AI::Operation::OperationDef & def, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2162610
    void SetTargetAndRallyPoints(const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x21626b0
    void UpdateEnemyInfo();
    // XP2 declaration 0x2162b20
    void UpdateUnits(bool lockTeamUnits, bool clearNewUnits);
    // XP2 declaration 0x2162f10
    bool IsActive() const;
    // XP2 declaration 0x2162f60
    bool MeetsMinimumRequirements() const;
    // XP2 declaration 0x2162fb0
    bool IsReady() const;
    // XP2 declaration 0x2163060
    bool IsFullStrength() const;
    // XP2 declaration 0x21630f0
    bool IsFinished() const;
    // XP2 declaration 0x2163230
    void SwitchToBackupTarget();
    // XP2 declaration 0x2163380
    void SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval);
    // XP2 declaration 0x2163470
    bool IsTargetValid(bool checkForBlocked) const;
    // XP2 declaration 0x2163c80
    void ClearBackupTarget();
    // XP2 declaration 0x2163cf0
    void LogStatus() const;
    // XP2 declaration 0x2163db0
    // DWARF: bool ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, bool ongoingRecruitment, int range);
    bool ChooseForRecruiting(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & possibleUnits, bool ongoingRecruitment, int range);
    // XP2 declaration 0x2164060
    bool AssignToTeam(GameCore::Unit::Instance * unit, unsigned int teamNumber);
    // XP2 declaration 0x2164160
    void RemoveUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2167480
    void SetControlId(GameCore::IDType id);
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
    // XP2 declaration 0x2702cf0
    int GetTargetStrength() const;
    // XP2 declaration 0x2702ea0
    const GameCore::Player::Instance * GetOwner() const;
    // XP2 declaration 0x2702eb0
    void SetWarReady(bool ready);
private:
    xp2::Type<"const int"> AI_OPERATION_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::AI::Operation::Operation>"> m_syncArchive;  // 0x0
    GameCore::Player::Instance * m_player;  // 0x98
    xp2::Type<"FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation>"> m_opDefinition;  // 0xa0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>"> m_controlId;  // 0x130
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::Operation>"> m_teams;  // 0x148
    xp2::Type<"FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>"> m_target;  // 0x170
    xp2::Type<"FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation>"> m_rallyPoint;  // 0x1a0
    xp2::Type<"FAutoVariable<int, GameCore::AI::Operation::Operation>"> m_blockedTurns;  // 0x1b8
    xp2::Type<"FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>"> m_backupTarget;  // 0x1d0
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Operation::Operation>"> m_forceTargetSwitch;  // 0x200
    xp2::Type<"FAutoVariable<int, GameCore::AI::Operation::Operation>"> m_opStrength;  // 0x218
    xp2::Type<"FAutoVariable<int, GameCore::AI::Operation::Operation>"> m_targetStrength;  // 0x230
    xp2::Type<"FAutoVariable<int, GameCore::AI::Operation::Operation>"> m_currentCombatStrength;  // 0x248
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Operation::Operation>"> m_forceReady;  // 0x260
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Operation::Operation>"> m_warReady;  // 0x278
    xp2::Type<"FAutoVariable<bool, GameCore::AI::Operation::Operation>"> m_isEmergency;  // 0x290
    xp2::Type<"GameCore::AI::CivKnowledge::ArmyInfo"> m_knownEnemies;  // 0x2a8
    xp2::Type<"GameCore::AI::CivKnowledge::CityKnowledgeList"> m_knownEnemyDistricts;  // 0x2c0
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>"> m_treeControlId;  // 0x2d8
    xp2::Type<"FAutoVariable<unsigned int, GameCore::AI::Operation::Operation>"> m_treeManagerId;  // 0x2f0
};

} // namespace xp2::GameCore::AI::Operation
