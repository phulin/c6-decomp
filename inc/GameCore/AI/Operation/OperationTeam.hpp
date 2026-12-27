#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI::Operation { struct TeamDefinition; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/AiTargetList.hpp"
#include "GameCore/AI/Operation/OPERATION_POINTS.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/UnitAITypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "String/Basic.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
    ~OperationTeam() = default;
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
