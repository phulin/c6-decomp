#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::Operation::Operation
namespace GameCore::AI::Operation {
class Operation {
public:
    // XP2 declaration 0x21618e0
    Operation();
    // XP2 declaration 0x2162060
    ~Operation();
    // XP2 declaration 0x2167480
    void SetControlId(GameCore::IDType id);
    // XP2 declaration 0x214eef0
    GameCore::IDType GetControlId() const;
    // XP2 declaration 0x2162370
    bool Initialize(GameCore::Player::Instance * player, GameCore::IDType id, const GameCore::AI::Operation::OperationDef & def, GameCore::PlayerTypes enemy, const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x2162610
    void SetTargetAndRallyPoints(const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally);
    // XP2 declaration 0x214f3a0
    void SetEnemyPlayer(GameCore::PlayerTypes player);
    // XP2 declaration 0x2162240
    void Uninitialize();
    // XP2 declaration 0x2162f10
    bool IsActive() const;
    // XP2 declaration 0x2162f60
    bool MeetsMinimumRequirements() const;
    // XP2 declaration 0x214f3c0
    void ForceReadiness();
    // XP2 declaration 0x2162fb0
    bool IsReady() const;
    // XP2 declaration 0x2163060
    bool IsFullStrength() const;
    // XP2 declaration 0x21630f0
    bool IsFinished() const;
    // XP2 declaration 0x2702eb0
    void SetWarReady(bool ready);
    // XP2 declaration 0x214f330
    bool IsWarReady() const;
    // XP2 declaration 0x214ee60
    void SetIsEmergency(bool emergency);
    // XP2 declaration 0x2702c30
    bool IsEmergencyOperation() const;
    // XP2 declaration 0x2162b20
    void UpdateUnits(bool lockTeamUnits, bool clearNewUnits);
    // XP2 declaration 0x21626b0
    void UpdateEnemyInfo();
    // XP2 declaration 0x2163380
    void SetBackupTarget(const GameCore::AI::Operation::OperationEvaluator & eval);
    // XP2 declaration 0x2163c80
    void ClearBackupTarget();
    // XP2 declaration 0x2163cf0
    void LogStatus() const;
    // XP2 declaration 0x2163db0
    bool ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, bool ongoingRecruitment, int range);
    // XP2 declaration 0x2164060
    bool AssignToTeam(GameCore::Unit::Instance * unit, uint teamNumber);
    // XP2 declaration 0x2164160
    void RemoveUnit(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x1fccea0
    GameCore::IDType GetTreeControlId() const;
    // XP2 declaration 0x1fcceb0
    GameCore::IDType GetTreeManagerId() const;
    // XP2 declaration 0x214ef60
    const GameCore::AI::Operation::OperationDef & GetOpDef() const;
    // XP2 declaration 0x215d1a0
    static int InitializeDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list);
    // XP2 declaration 0x215d580
    static int ModifyDefinitionList(const char * listName, GameCore::AI::Operation::OperationDefList & list);
    // XP2 declaration 0x2702ea0
    const GameCore::Player::Instance * GetOwner() const;
    // XP2 declaration 0x208e9c0
    const GameCore::PlayerTypes GetEnemyPlayer() const;
    // XP2 declaration 0x208e9d0
    const GameCore::AI::AiTargetType GetTargetType() const;
    // XP2 declaration 0x206dfc0
    const GameCore::PlotCoord & GetTargetPoint() const;
    // XP2 declaration 0x215d5b0
    GameCore::UnitTypes GetNeededUnit() const;
    // XP2 declaration 0x215d620
    bool MatchUnitsForFormation(int teamIndex, uint combatTag, uint civilianTag, uint supportTag, uint navalTag);
    // XP2 declaration 0x215dd70
    bool DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x214ee50
    int GetCombatStrength() const;
    // XP2 declaration 0x2702cf0
    int GetTargetStrength() const;
    // XP2 declaration 0x2702c80
    bool HasBackupTarget() const;
    // XP2 declaration 0x26e6170
    void ForceTargetSwitch();
    // XP2 declaration 0x2163230
    void SwitchToBackupTarget();
    // XP2 declaration 0x2163470
    bool IsTargetValid(bool checkForBlocked) const;
    // XP2 declaration 0x214f610
    FAutoArchive & GetAutoArchive();
    // XP2 declaration 0x215c970
    AutoVariableString toString() const;
private:
    using iterator = Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // XP2 declaration 0x26d7620
    GameCore::AI::Operation::Operation::iterator begin();
    // XP2 declaration 0x214f340
    GameCore::AI::Operation::Operation::const_iterator begin() const;
    // XP2 declaration 0x26d7640
    GameCore::AI::Operation::Operation::iterator end();
    // XP2 declaration 0x214f350
    GameCore::AI::Operation::Operation::const_iterator end() const;
    static const int AI_OPERATION_LOGGING = 1377008191;
    // XP2 declaration 0x215dec0
    void InitializeTeamDefs();
private:
    // XP2 declaration 0x215d1d0
    static void FillInList(GameCore::AI::Operation::OperationDefList & list);
    // XP2 declaration 0x215c8c0
    void InitArchive();
    // XP2 declaration 0x215de60
    static void SyncTeamDefs(FAutoVariableBase * teams);
    FAutoArchiveClassContainer<GameCore::AI::Operation::Operation> m_syncArchive;  // offset 0x0
    GameCore::Player::Instance * m_player;  // offset 0x98
    FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation> m_opDefinition;  // offset 0xa0
    FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> m_controlId;  // offset 0x130
    FAutoVariable<Types::Vector<GameCore::AI::Operation::OperationTeam, Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::Operation> m_teams;  // offset 0x148
    FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation> m_target;  // offset 0x170
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation> m_rallyPoint;  // offset 0x1a0
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_blockedTurns;  // offset 0x1b8
    FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation> m_backupTarget;  // offset 0x1d0
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_forceTargetSwitch;  // offset 0x200
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_opStrength;  // offset 0x218
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_targetStrength;  // offset 0x230
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_currentCombatStrength;  // offset 0x248
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_forceReady;  // offset 0x260
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_warReady;  // offset 0x278
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_isEmergency;  // offset 0x290
    GameCore::AI::CivKnowledge::ArmyInfo m_knownEnemies;  // offset 0x2a8
    GameCore::AI::CivKnowledge::CityKnowledgeList m_knownEnemyDistricts;  // offset 0x2c0
    FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> m_treeControlId;  // offset 0x2d8
    FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> m_treeManagerId;  // offset 0x2f0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationConditionFunctions
namespace GameCore::AI::Operation {
class OperationConditionFunctions {
public:
    // XP2 declaration 0x21018b0
    ~OperationConditionFunctions();
    // XP2 declaration 0x215e070
    OperationConditionFunctions();
    // XP2 declaration 0x215e0a0
    void Initialize();
    // XP2 declaration 0x215e170
    void Uninitialize();
    // XP2 declaration 0x215dfc0
    bool MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation);
private:
    eastl::hash_map<unsigned int, std::__1::function<bool (const GameCore::AI::Operation::Operation *)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_operationConditionFunctions;  // offset 0x0
    // XP2 declaration 0x215e110
    bool IsCoastalTarget(const GameCore::AI::Operation::Operation * op);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationDef
namespace GameCore::AI::Operation {
struct OperationDef {
public:
    // XP2 declaration 0x21591e0
    ~OperationDef();
    // XP2 declaration 0x2169ab0
    GameCore::AI::Operation::OperationDef & operator=(const GameCore::AI::Operation::OperationDef &);
    // XP2 declaration 0x215cec0
    OperationDef();
    // XP2 declaration 0x215cf90
    OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName);
    // XP2 declaration 0x215d080
    OperationDef(const GameCore::AI::Operation::OperationDef & rhs);
    String::Basic OpName;  // offset 0x0
    String::Basic EnemyType;  // offset 0x8
    String::Basic TargetLuaScript;  // offset 0x10
    String::Basic ActiveEmergency;  // offset 0x18
    int NameHash;  // offset 0x20
    int OpType;  // offset 0x24
    GameCore::AI::AiTargetType TargetType;  // offset 0x28
    int TargetParameter;  // offset 0x2c
    bool UpdateTeamPoints;  // offset 0x30
    String::Basic BehaviorTreeName;  // offset 0x38
    GameCore::AI::Control::ControlPriority Priority;  // offset 0x40
    Types::Vector<GameCore::AI::Operation::TeamDefinition, Types::LinearAlloc::Default<1, 0> > Teams;  // offset 0x48
    int MaxDistInRegion;  // offset 0x60
    int MaxDistInArea;  // offset 0x64
    int MaxDistInWorld;  // offset 0x68
    int MaxTargetStrength;  // offset 0x6c
    int MaxTargetDefense;  // offset 0x70
    float MinOddsOfSuccess;  // offset 0x74
    bool SelfStart;  // offset 0x78
    bool MustBeAtWar;  // offset 0x79
    bool MustHaveNukes;  // offset 0x7a
    int MustHaveMinUnits;  // offset 0x7c
    // XP2 declaration 0x215cbc0
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationTarget
namespace GameCore::AI::Operation {
struct OperationTarget {
public:
    // XP2 declaration 0x216d740
    GameCore::AI::Operation::OperationTarget & operator=(GameCore::AI::Operation::OperationTarget &&);
    // XP2 declaration 0x216fdb0
    GameCore::AI::Operation::OperationTarget & operator=(const GameCore::AI::Operation::OperationTarget &);
    // XP2 declaration 0x215e040
    OperationTarget();
    GameCore::PlayerTypes Enemy;  // offset 0x0
    GameCore::AI::AiTargetType TargetType;  // offset 0x4
    GameCore::PlotCoord Location;  // offset 0x8
    GameCore::PlotCoord Rally;  // offset 0x10
    GameCore::Player::ComponentID TargetId;  // offset 0x18
    // XP2 declaration 0x215cc70
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationTeam
namespace GameCore::AI::Operation {
class OperationTeam {
public:
    // XP2 declaration 0x21676d0
    OperationTeam(const GameCore::AI::Operation::OperationTeam &);
    // XP2 declaration 0x215e180
    OperationTeam();
    // XP2 declaration 0x215e2f0
    ~OperationTeam();
    // XP2 declaration 0x215c8b0
    void Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def);
    // XP2 declaration 0x215e350
    bool IsReady(const GameCore::Player::Instance * player, bool isEmergency) const;
    // XP2 declaration 0x215e410
    bool IsFullStrengfth(const GameCore::Player::Instance * player, bool isEmergency) const;
    // XP2 declaration 0x2167510
    bool MeetsMinimumRequirements() const;
    // XP2 declaration 0x215e420
    int UpdateUnits(GameCore::IDType controllingTree, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits);
    // XP2 declaration 0x2161420
    void UpdateMovePoints();
    // XP2 declaration 0x215ef50
    bool ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const String::Basic & opName);
    // XP2 declaration 0x21601c0
    void AssignToTeam(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2160260
    bool HasUnit(const GameCore::Unit::Instance * unit) const;
    // XP2 declaration 0x21602d0
    void RemoveUnit(GameCore::IDType unitId);
    // XP2 declaration 0x215d610
    GameCore::UnitTypes GetNeededUnit() const;
    // XP2 declaration 0x2160330
    void LogStatus(int gameTurn, GameCore::PlayerTypes playerId, const char * opName, uint teamNumber) const;
    // XP2 declaration 0x214f360
    const GameCore::PlotCoord & GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const;
    // XP2 declaration 0x21674e0
    void SetRallyPoint(const GameCore::PlotCoord & rally);
    // XP2 declaration 0x21674f0
    void SetTargetPoint(const GameCore::PlotCoord & target);
    // XP2 declaration 0x21604b0
    int FindBattleLinesAgainst(GameCore::PlayerTypes enemyPlayer, const char * operationName);
    // XP2 declaration 0x26f4a60
    bool HasEnemiesInArea() const;
    // No separate body
    const GameCore::AI::AiTargetList & GetTeamEnemies() const;
    // XP2 declaration 0x26f4ab0
    int GetStrengthAdvantage() const;
    // XP2 declaration 0x26d8160
    void AddEndangeredUnit(GameCore::IDType unitId);
    // XP2 declaration 0x26f4aa0
    const GameCore::IdList & GetEndangeredMembers() const;
    // XP2 declaration 0x215d910
    bool MatchUnitsForFormation(GameCore::UnitAITypes combatTag, GameCore::UnitAITypes civilianTag, GameCore::UnitAITypes supportTag, GameCore::UnitAITypes navalTag);
    // XP2 declaration 0x215dde0
    bool DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x26f4a70
    const GameCore::IdList & GetNewUnits() const;
    // XP2 declaration 0x2161310
    int AddUnitList();
    // XP2 declaration 0x2702c40
    bool HasUnitList(uint list) const;
    // XP2 declaration 0x2161360
    GameCore::IdList & GetUnitList(uint list);
    // XP2 declaration 0x2161390
    const GameCore::IdList & GetUnitList(uint list) const;
    // XP2 declaration 0x21613c0
    GameCore::PlotCoord & GetUnitListLocation(uint list);
    // XP2 declaration 0x21613f0
    const GameCore::PlotCoord & GetUnitListLocation(uint list) const;
    // XP2 declaration 0x2702cb0
    bool HasUnitListLocation(uint list) const;
private:
    using iterator = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    // XP2 declaration 0x26d7660
    GameCore::AI::Operation::OperationTeam::iterator begin();
    // XP2 declaration 0x214f370
    GameCore::AI::Operation::OperationTeam::const_iterator begin() const;
    // XP2 declaration 0x26d7670
    GameCore::AI::Operation::OperationTeam::iterator end();
    // XP2 declaration 0x214f380
    GameCore::AI::Operation::OperationTeam::const_iterator end() const;
    // XP2 declaration 0x26f4a80
    uint size() const;
    // XP2 declaration 0x215cd50
    AutoVariableString toString() const;
private:
    struct FormationPairs;
    // XP2 declaration 0x215f340
    bool RecruitToMinimums(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & recruitFrom, Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & desiredUnits, const String::Basic & opName);
    // XP2 declaration 0x215fa40
    bool RecruitToStrength(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & recruitFrom, Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const String::Basic & opName);
    GameCore::Player::Instance * m_player;  // offset 0x0
    const GameCore::AI::Operation::TeamDefinition * m_teamDef;  // offset 0x8
    bool m_isAtMinimums;  // offset 0x10
    bool m_isReady;  // offset 0x11
    bool m_isFullStrength;  // offset 0x12
    GameCore::UnitTypes m_neededUnit;  // offset 0x14
    GameCore::IdList m_teamMembers;  // offset 0x18
    Types::Vector<int, Types::LinearAlloc::Default<1, 0> > m_perRequirement;  // offset 0x30
    GameCore::IdList m_newTeamMembers;  // offset 0x48
    Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> > m_memberStorageLocation;  // offset 0x60
    Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> > m_memberStorage;  // offset 0x78
    bool m_hasEnemiesNear;  // offset 0x90
    int m_localEnemyStrength;  // offset 0x94
    int m_localTeamStrength;  // offset 0x98
    GameCore::IdList m_endangeredMembers;  // offset 0xa0
    GameCore::AI::AiTargetList m_teamTargets;  // offset 0xb8
    Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1, 0> > m_formationPairs;  // offset 0xd0
    GameCore::PlotCoord m_opPositions[6];  // offset 0xe8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationTeam::FormationPairs
namespace GameCore::AI::Operation {
struct OperationTeam::FormationPairs {
public:
    // XP2 declaration 0x2166c80
    FormationPairs();
    // XP2 declaration 0x2168240
    FormationPairs(const GameCore::AI::Operation::OperationTeam::FormationPairs &);
    // XP2 declaration 0x21682e0
    FormationPairs(GameCore::AI::Operation::OperationTeam::FormationPairs &&);
    GameCore::IDType FirstUnit;  // offset 0x0
    GameCore::IDType SecondUnit;  // offset 0x4
    GameCore::PlotCoord Location;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::OperationsListReader
namespace GameCore::AI::Operation {
class OperationsListReader {
public:
    // XP2 declaration 0x21693b0
    static const char * GetBaseListQuery();
    // XP2 declaration 0x2169380
    static const char * GetListSizeQuery();
    // XP2 declaration 0x21693c0
    static const char * GetValueQuery();
    // XP2 declaration 0x21693d0
    static void Apply(Database::IDatabaseQuery1 * query, GameCore::AI::Operation::OperationDefList & curList);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::TeamDefinition
namespace GameCore::AI::Operation {
struct TeamDefinition {
public:
    // XP2 declaration 0x21592b0
    ~TeamDefinition();
    // XP2 declaration 0x2168ba0
    TeamDefinition(GameCore::AI::Operation::TeamDefinition &&);
    // XP2 declaration 0x2169260
    TeamDefinition(const GameCore::AI::Operation::TeamDefinition &);
    // XP2 declaration 0x215ce90
    TeamDefinition();
    int MinUnits;  // offset 0x0
    int MaxUnits;  // offset 0x4
    float StrengthAdvantage;  // offset 0x8
    float OngoingStrengthAdvantage;  // offset 0xc
    bool SafeRallyPoint;  // offset 0x10
    uint ConditionHash;  // offset 0x14
    Types::Vector<GameCore::AI::Operation::TeamRequirement, Types::LinearAlloc::Default<1, 0> > Requirements;  // offset 0x18
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Operation::TeamRequirement
namespace GameCore::AI::Operation {
struct TeamRequirement {
public:
    int UnitTagHash;  // offset 0x0
    int UnitRequirementHash;  // offset 0x4
    int MinUnits;  // offset 0x8
    int MaxUnits;  // offset 0xc
    float MinPercentage;  // offset 0x10
    float MaxPercentage;  // offset 0x14
    bool ReconsiderUntilReady;  // offset 0x18
    // XP2 declaration 0x2169d00
    TeamRequirement();
};
}
#endif // XP2 scaffold
