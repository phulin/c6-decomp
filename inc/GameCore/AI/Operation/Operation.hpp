#pragma once

#include "Libraries.hpp"

class AutoVariableString;
class FAutoArchive;
class FAutoVariableBase;
namespace GameCore::AI::Operation { class OperationEvaluator; }
namespace GameCore::AI::Operation { class OperationTeam; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/AiTargetType.hpp"
#include "GameCore/AI/CivKnowledge.hpp"
#include "GameCore/AI/Operation/OperationDef.hpp"
#include "GameCore/AI/Operation/OperationDefList.hpp"
#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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

} // namespace GameCore::AI::Operation
