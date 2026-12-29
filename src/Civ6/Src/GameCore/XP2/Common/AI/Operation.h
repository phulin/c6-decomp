#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI::Operation {

struct TeamRequirement {
    int UnitTagHash;
    int UnitRequirementHash;
    int MinUnits;
    int MaxUnits;
    float MinPercentage;
    float MaxPercentage;
    bool ReconsiderUntilReady;
    // XP2 declaration 0x2169d00
    TeamRequirement();
};

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation { struct TeamRequirement; }

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::Operation {

struct TeamDefinition {
    int MinUnits;
    int MaxUnits;
    float StrengthAdvantage;
    float OngoingStrengthAdvantage;
    bool SafeRallyPoint;
    uint ConditionHash;
    ::Types::Vector<GameCore::AI::Operation::TeamRequirement, ::Types::LinearAlloc::Default<1, 0> > Requirements;
    // XP2 declaration 0x215ce90
    TeamDefinition();
};

} // namespace GameCore::AI::Operation

class AutoVariableString;
namespace GameCore::AI::Operation { struct TeamDefinition; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::Operation {

struct OperationDef {
    ::String::Basic OpName;
    ::String::Basic EnemyType;
    ::String::Basic TargetLuaScript;
    ::String::Basic ActiveEmergency;
    int NameHash;
    int OpType;
    GameCore::AI::AiTargetType TargetType;
    int TargetParameter;
    bool UpdateTeamPoints;
    ::String::Basic BehaviorTreeName;
    GameCore::AI::Control::ControlPriority Priority;
    ::Types::Vector<GameCore::AI::Operation::TeamDefinition, ::Types::LinearAlloc::Default<1, 0> > Teams;
    int MaxDistInRegion;
    int MaxDistInArea;
    int MaxDistInWorld;
    int MaxTargetStrength;
    int MaxTargetDefense;
    float MinOddsOfSuccess;
    bool SelfStart;
    bool MustBeAtWar;
    bool MustHaveNukes;
    int MustHaveMinUnits;
    // XP2 declaration 0x215cec0
    OperationDef();
    // XP2 declaration 0x215cf90
    OperationDef(const char * opName, int nameHash, GameCore::AI::AiTargetType targetType, const char * treeName);
    // XP2 declaration 0x215d080
    OperationDef(const GameCore::AI::Operation::OperationDef & rhs);
    // XP2 declaration 0x215cbc0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation { struct OperationDef; }

namespace GameCore::AI::Operation {

using OperationDefList = ::Types::Vector<GameCore::AI::Operation::OperationDef, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::Operation

class AutoVariableString;

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::AI::Operation {

struct OperationTarget {
    GameCore::PlayerTypes Enemy;
    GameCore::AI::AiTargetType TargetType;
    GameCore::PlotCoord Location;
    GameCore::PlotCoord Rally;
    GameCore::Player::ComponentID TargetId;
    // XP2 declaration 0x215e040
    OperationTarget();
    // XP2 declaration 0x215cc70
    AutoVariableString toString() const;
};

enum OPERATION_POINTS { OP_NO_POSITION = -1, OP_RALLY_POSITION = 0, OP_TARGET_POSITION = 1, OP_RETREAT_POSITION = 2, OP_CURRENT_TEAM_POSITION = 3, OP_BATTLE_POSITION = 4, OP_NONWAR_TARGET_POSITION = 5, NUM_OP_POSITIONS = 6, };

} // namespace GameCore::AI::Operation

namespace GameCore::AI::Operation { class Operation; }

namespace GameCore::AI::Operation {

class OperationConditionFunctions {
    eastl::hash_map<unsigned int, std::function<bool (const GameCore::AI::Operation::Operation *)>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false> m_operationConditionFunctions;
public:
    // XP2 declaration 0x215e070
    OperationConditionFunctions();
    // XP2 declaration 0x215e0a0
    void Initialize();
    // XP2 declaration 0x215e170
    void Uninitialize();
    // XP2 declaration 0x215dfc0
    bool MeetsCondition(uint conditionHash, const GameCore::AI::Operation::Operation * operation);
private:
    // XP2 declaration 0x215e110
    bool IsCoastalTarget(const GameCore::AI::Operation::Operation * op);
};

} // namespace GameCore::AI::Operation

class AutoVariableString;
namespace GameCore::AI::Operation { struct TeamDefinition; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"

namespace GameCore::AI::Operation { class OperationTeam; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Operation::OperationTeam &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Operation::OperationTeam &);
}

namespace GameCore::AI::Operation {

class OperationTeam {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Operation::OperationTeam &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Operation::OperationTeam &);
public:
    struct FormationPairs;
private:
    using iterator = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    struct FormationPairs {
        GameCore::IDType FirstUnit;
        GameCore::IDType SecondUnit;
        GameCore::PlotCoord Location;
    };
private:
    GameCore::Player::Instance * m_player;
    const GameCore::AI::Operation::TeamDefinition * m_teamDef;
    bool m_isAtMinimums;
    bool m_isReady;
    bool m_isFullStrength;
    GameCore::UnitTypes m_neededUnit;
    GameCore::IdList m_teamMembers;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_perRequirement;
    GameCore::IdList m_newTeamMembers;
    ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0> > m_memberStorageLocation;
    ::Types::Vector<::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> >, ::Types::LinearAlloc::Default<1, 0> > m_memberStorage;
    bool m_hasEnemiesNear;
    int m_localEnemyStrength;
    int m_localTeamStrength;
    GameCore::IdList m_endangeredMembers;
    GameCore::AI::AiTargetList m_teamTargets;
    ::Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, ::Types::LinearAlloc::Default<1, 0> > m_formationPairs;
    GameCore::PlotCoord m_opPositions[6];
public:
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
    bool ChooseForRecruiting(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const ::String::Basic & opName);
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
    // XP2 declaration 0x215f340
    bool RecruitToMinimums(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & recruitFrom, ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & desiredUnits, const ::String::Basic & opName);
    // XP2 declaration 0x215fa40
    bool RecruitToStrength(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & recruitFrom, ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const ::String::Basic & opName);
};

} // namespace GameCore::AI::Operation

class AutoVariableString;
class FAutoArchive;
class FAutoVariableBase;
namespace GameCore::AI::Operation { class OperationEvaluator; }
namespace GameCore::AI::Operation { class OperationTeam; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI::Operation { class Operation; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::Operation::Operation &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::Operation::Operation &);
}

namespace GameCore::AI::Operation {

class Operation {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::Operation::Operation &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::Operation::Operation &);
    using iterator = ::Types::Vector<GameCore::AI::Operation::OperationTeam, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::Operation::OperationTeam, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
public:
    static const int AI_OPERATION_LOGGING = 1377008191;
private:
    FAutoArchiveClassContainer<GameCore::AI::Operation::Operation> m_syncArchive;
    GameCore::Player::Instance * m_player;
    FAutoVariable<GameCore::AI::Operation::OperationDef, GameCore::AI::Operation::Operation> m_opDefinition;
    FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> m_controlId;
    FAutoVariable<::Types::Vector<GameCore::AI::Operation::OperationTeam, ::Types::LinearAlloc::Default<1, 0> >, GameCore::AI::Operation::Operation> m_teams;
    FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation> m_target;
    FAutoVariable<GameCore::PlotCoord, GameCore::AI::Operation::Operation> m_rallyPoint;
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_blockedTurns;
    FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation> m_backupTarget;
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_forceTargetSwitch;
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_opStrength;
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_targetStrength;
    FAutoVariable<int, GameCore::AI::Operation::Operation> m_currentCombatStrength;
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_forceReady;
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_warReady;
    FAutoVariable<bool, GameCore::AI::Operation::Operation> m_isEmergency;
    GameCore::AI::CivKnowledge::ArmyInfo m_knownEnemies;
    GameCore::AI::CivKnowledge::CityKnowledgeList m_knownEnemyDistricts;
    FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> m_treeControlId;
    FAutoVariable<unsigned int, GameCore::AI::Operation::Operation> m_treeManagerId;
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
    bool ChooseForRecruiting(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & possibleUnits, bool ongoingRecruitment, int range);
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
    // XP2 declaration 0x26d7620
    GameCore::AI::Operation::Operation::iterator begin();
    // XP2 declaration 0x214f340
    GameCore::AI::Operation::Operation::const_iterator begin() const;
    // XP2 declaration 0x26d7640
    GameCore::AI::Operation::Operation::iterator end();
    // XP2 declaration 0x214f350
    GameCore::AI::Operation::Operation::const_iterator end() const;
    // XP2 declaration 0x215dec0
    void InitializeTeamDefs();
private:
    // XP2 declaration 0x215d1d0
    static void FillInList(GameCore::AI::Operation::OperationDefList & list);
    // XP2 declaration 0x215c8c0
    void InitArchive();
    // XP2 declaration 0x215de60
    static void SyncTeamDefs(FAutoVariableBase * teams);
};

inline TeamRequirement::TeamRequirement() {
    UnitTagHash = UnitRequirementHash = MinUnits = MaxUnits = -1;
    MinPercentage = 0;
    MaxPercentage = 1;
    ReconsiderUntilReady = false;
}
}

namespace GameCore::AI::Operation {
inline TeamDefinition::TeamDefinition()
    : MinUnits(-1), MaxUnits(-1), StrengthAdvantage(0), OngoingStrengthAdvantage(0),
      SafeRallyPoint(false), ConditionHash(UINT32_MAX) {}
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x26f4ab0
inline int OperationTeam::GetStrengthAdvantage() const {
    return int(unsigned(m_localTeamStrength) - unsigned(m_localEnemyStrength));
}

} // namespace GameCore::AI::Operation

inline bool GameCore::AI::Operation::OperationTeam::MeetsMinimumRequirements() const {
    return m_isAtMinimums;
}
inline bool GameCore::AI::Operation::OperationTeam::HasEnemiesInArea() const {
    return m_hasEnemiesNear;
}

namespace GameCore::AI::Operation {
inline void OperationTeam::AddEndangeredUnit(GameCore::IDType unitId) {
    m_endangeredMembers.push_back(unitId);
}
}
namespace GameCore::AI::Operation {
inline uint OperationTeam::size() const {
    return static_cast<unsigned>(m_teamMembers.size());
}
}
namespace GameCore::AI::Operation {
inline const GameCore::IdList & OperationTeam::GetEndangeredMembers() const {
    return m_endangeredMembers;
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::HasUnitList(uint list) const {
    return list < m_memberStorage.size();
}
}
namespace GameCore::AI::Operation {
inline void OperationTeam::SetRallyPoint(const GameCore::PlotCoord & rally) {
    m_opPositions[OP_RALLY_POSITION] = rally;
}
}
namespace GameCore::AI::Operation {
inline void OperationTeam::SetTargetPoint(const GameCore::PlotCoord & target) {
    m_opPositions[OP_TARGET_POSITION] = target;
}
}
namespace GameCore::AI::Operation {
inline bool OperationTeam::HasUnitListLocation(uint list) const {
    return list < m_memberStorageLocation.size();
}
}

namespace GameCore::AI::Operation {
inline OperationTeam::iterator OperationTeam::begin() {
    return m_teamMembers.begin();
}
}
namespace GameCore::AI::Operation {
inline OperationTeam::iterator OperationTeam::end() {
    return m_teamMembers.end();
}
}

namespace GameCore::AI::Operation {
inline const GameCore::PlotCoord & OperationTeam::GetUnitListLocation(uint list) const {
    return m_memberStorageLocation[list < m_memberStorageLocation.size() ? list : 0];
}
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214f360
inline const GameCore::PlotCoord & OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    return m_opPositions[int(point)];
}

// Linux XP2 RVA 0x26f4a70
inline const GameCore::IdList & OperationTeam::GetNewUnits() const {
    return m_newTeamMembers;
}

// Linux XP2 RVA 0x214f370
inline OperationTeam::const_iterator OperationTeam::begin() const {
    return m_teamMembers.begin();
}

// Linux XP2 RVA 0x214f380
inline OperationTeam::const_iterator OperationTeam::end() const {
    return m_teamMembers.end();
}

} // namespace GameCore::AI::Operation

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
namespace GameCore::AI::Operation {
inline void Operation::SetIsEmergency(bool emergency) {
    m_isEmergency = emergency;
}
}
namespace GameCore::AI::Operation {
inline void Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    m_target.edit().Enemy = player;
}
}
namespace GameCore::AI::Operation {
inline FAutoArchive & Operation::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI::Operation {
inline void Operation::ForceTargetSwitch() {
    m_forceTargetSwitch = true;
}
}
namespace GameCore::AI::Operation {
inline const GameCore::Player::Instance * Operation::GetOwner() const {
    return m_player;
}
}
namespace GameCore::AI::Operation {
inline void Operation::SetWarReady(bool ready) {
    m_warReady = ready;
}
}
namespace GameCore::AI::Operation {
inline GameCore::IDType Operation::GetControlId() const {
    return m_controlId.get();
}
}
namespace GameCore::AI::Operation {
inline const GameCore::AI::AiTargetType Operation::GetTargetType() const {
    return m_target.get().TargetType;
}
}
namespace GameCore::AI::Operation {
inline Operation::const_iterator Operation::end() const {
    return m_teams.get().end();
}
}
namespace GameCore::AI::Operation {
inline Operation::const_iterator Operation::begin() const {
    return m_teams.get().begin();
}
}
namespace GameCore::AI::Operation {
inline Operation::iterator Operation::begin() {
    return m_teams.edit().begin();
}
}
namespace GameCore::AI::Operation {
inline Operation::iterator Operation::end() {
    return m_teams.edit().end();
}
}
inline bool GameCore::AI::Operation::Operation::IsWarReady() const { return m_warReady.get(); }
inline bool GameCore::AI::Operation::Operation::IsEmergencyOperation() const { return m_isEmergency.get(); }
inline const GameCore::AI::Operation::OperationDef & GameCore::AI::Operation::Operation::GetOpDef() const { return m_opDefinition.get(); }
inline int GameCore::AI::Operation::Operation::GetCombatStrength() const { return m_opStrength.get(); }
inline int GameCore::AI::Operation::Operation::GetTargetStrength() const { return m_targetStrength.get(); }

namespace GameCore::AI::Operation {
inline void Operation::ForceReadiness() {
    m_forceReady = true;
}
}
namespace GameCore::AI::Operation {
inline void Operation::SetControlId(GameCore::IDType id) {
    m_controlId = id;
    InitArchive();
}
}
namespace GameCore::AI::Operation {
inline bool Operation::HasBackupTarget() const {
    return m_backupTarget.get().Location.IsValid() && m_backupTarget.get().TargetType == m_target.get().TargetType;
}
}

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x1fcceb0
inline GameCore::IDType Operation::GetTreeManagerId() const {
    return m_treeManagerId.get();
}

// Linux XP2 RVA 0x1fccea0
inline GameCore::IDType Operation::GetTreeControlId() const {
    return m_treeControlId.get();
}

// Linux XP2 RVA 0x208e9c0
inline const GameCore::PlayerTypes Operation::GetEnemyPlayer() const {
    return m_target.get().Enemy;
}

// Linux XP2 RVA 0x206dfc0
inline const GameCore::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.get().Location;
}

} // namespace GameCore::AI::Operation
