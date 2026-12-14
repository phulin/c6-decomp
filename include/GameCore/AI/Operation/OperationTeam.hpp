#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::Operation {

class OperationTeam {
public:
    class FormationPairs;
    // XP2 declaration 0x214f360
    const GameCore::PlotCoord & GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const;
    // XP2 declaration 0x214f370
    // DWARF: GameCore::AI::Operation::OperationTeam::const_iterator begin() const;
    xp2::Type<"GameCore::AI::Operation::OperationTeam::const_iterator"> begin() const;
    // XP2 declaration 0x214f380
    // DWARF: GameCore::AI::Operation::OperationTeam::const_iterator end() const;
    xp2::Type<"GameCore::AI::Operation::OperationTeam::const_iterator"> end() const;
    // XP2 declaration 0x215c8b0
    void Initialize(GameCore::Player::Instance * player, const GameCore::AI::Operation::TeamDefinition & def);
    // XP2 declaration 0x215cd50
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x215d610
    GameCore::UnitTypes GetNeededUnit() const;
    // XP2 declaration 0x215d910
    bool MatchUnitsForFormation(GameCore::UnitAITypes combatTag, GameCore::UnitAITypes civilianTag, GameCore::UnitAITypes supportTag, GameCore::UnitAITypes navalTag);
    // XP2 declaration 0x215dde0
    bool DoesUnitNeedFormation(GameCore::IDType unit, GameCore::IDType & partner, GameCore::PlotCoord & location) const;
    // XP2 declaration 0x215e180
    OperationTeam();
    // XP2 declaration 0x215e2f0
    ~OperationTeam();
    // XP2 declaration 0x215e350
    bool IsReady(const GameCore::Player::Instance * player, bool isEmergency) const;
    // XP2 declaration 0x215e410
    bool IsFullStrengfth(const GameCore::Player::Instance * player, bool isEmergency) const;
    // XP2 declaration 0x215e420
    int UpdateUnits(GameCore::IDType controllingTree, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool lockTeams, bool clearNewUnits);
    // XP2 declaration 0x215ef50
    // DWARF: bool ChooseForRecruiting(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const String::Basic & opName);
    bool ChooseForRecruiting(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & possibleUnits, GameCore::FixedPoint enemyStrength, const GameCore::Player::Instance * enemy, bool ongoingRecruitment, int range, const String::Basic & opName);
private:
    // XP2 declaration 0x215f340
    // DWARF: bool RecruitToMinimums(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & recruitFrom, Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & desiredUnits, const String::Basic & opName);
    bool RecruitToMinimums(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & recruitFrom, xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & desiredUnits, const String::Basic & opName);
    // XP2 declaration 0x215fa40
    // DWARF: bool RecruitToStrength(Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & recruitFrom, Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> > & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const String::Basic & opName);
    bool RecruitToStrength(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & recruitFrom, xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & desiredUnits, int enemyStrength, GameCore::FixedPoint advantageNeeded, const String::Basic & opName);
public:
    // XP2 declaration 0x21601c0
    void AssignToTeam(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2160260
    bool HasUnit(const GameCore::Unit::Instance * unit) const;
    // XP2 declaration 0x21602d0
    void RemoveUnit(GameCore::IDType unitId);
    // XP2 declaration 0x2160330
    void LogStatus(int gameTurn, GameCore::PlayerTypes playerId, const char * opName, unsigned int teamNumber) const;
    // XP2 declaration 0x21604b0
    int FindBattleLinesAgainst(GameCore::PlayerTypes enemyPlayer, const char * operationName);
    // XP2 declaration 0x2161310
    int AddUnitList();
    // XP2 declaration 0x2161360
    GameCore::IdList & GetUnitList(unsigned int list);
    // XP2 declaration 0x2161390
    const GameCore::IdList & GetUnitList(unsigned int list) const;
    // XP2 declaration 0x21613c0
    GameCore::PlotCoord & GetUnitListLocation(unsigned int list);
    // XP2 declaration 0x21613f0
    const GameCore::PlotCoord & GetUnitListLocation(unsigned int list) const;
    // XP2 declaration 0x2161420
    void UpdateMovePoints();
    // XP2 declaration 0x21674e0
    void SetRallyPoint(const GameCore::PlotCoord & rally);
    // XP2 declaration 0x21674f0
    void SetTargetPoint(const GameCore::PlotCoord & target);
    // XP2 declaration 0x2167510
    bool MeetsMinimumRequirements() const;
    // XP2 declaration 0x21676d0
    OperationTeam(const GameCore::AI::Operation::OperationTeam &);
    // XP2 declaration 0x26d7660
    // DWARF: GameCore::AI::Operation::OperationTeam::iterator begin();
    xp2::Type<"GameCore::AI::Operation::OperationTeam::iterator"> begin();
    // XP2 declaration 0x26d7670
    // DWARF: GameCore::AI::Operation::OperationTeam::iterator end();
    xp2::Type<"GameCore::AI::Operation::OperationTeam::iterator"> end();
    // XP2 declaration 0x26d8160
    void AddEndangeredUnit(GameCore::IDType unitId);
    // XP2 declaration 0x26f4a60
    bool HasEnemiesInArea() const;
    // XP2 declaration 0x26f4a70
    const GameCore::IdList & GetNewUnits() const;
    // XP2 declaration 0x26f4a80
    unsigned int size() const;
    // XP2 declaration 0x26f4aa0
    const GameCore::IdList & GetEndangeredMembers() const;
    // XP2 declaration 0x26f4ab0
    int GetStrengthAdvantage() const;
    // XP2 declaration 0x2702c40
    bool HasUnitList(unsigned int list) const;
    // XP2 declaration 0x2702cb0
    bool HasUnitListLocation(unsigned int list) const;
private:
    GameCore::Player::Instance * m_player;  // 0x0
    const GameCore::AI::Operation::TeamDefinition * m_teamDef;  // 0x8
    bool m_isAtMinimums;  // 0x10
    bool m_isReady;  // 0x11
    bool m_isFullStrength;  // 0x12
    GameCore::UnitTypes m_neededUnit;  // 0x14
    GameCore::IdList m_teamMembers;  // 0x18
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_perRequirement;  // 0x30
    GameCore::IdList m_newTeamMembers;  // 0x48
    xp2::Type<"Types::Vector<GameCore::PlotCoord, Types::LinearAlloc::Default<1, 0> >"> m_memberStorageLocation;  // 0x60
    xp2::Type<"Types::Vector<Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0> >, Types::LinearAlloc::Default<1, 0> >"> m_memberStorage;  // 0x78
    bool m_hasEnemiesNear;  // 0x90
    int m_localEnemyStrength;  // 0x94
    int m_localTeamStrength;  // 0x98
    GameCore::IdList m_endangeredMembers;  // 0xa0
    GameCore::AI::AiTargetList m_teamTargets;  // 0xb8
    xp2::Type<"Types::Vector<GameCore::AI::Operation::OperationTeam::FormationPairs, Types::LinearAlloc::Default<1, 0> >"> m_formationPairs;  // 0xd0
    xp2::Type<"GameCore::PlotCoord[6]"> m_opPositions;  // 0xe8
};

class OperationTeam::FormationPairs {
public:
    // XP2 declaration 0x2166c80
    FormationPairs();
    // XP2 declaration 0x2168240
    FormationPairs(const OperationTeam::FormationPairs &);
    // XP2 declaration 0x21682e0
    FormationPairs(OperationTeam::FormationPairs &&);
private:
    GameCore::IDType FirstUnit;  // 0x0
    GameCore::IDType SecondUnit;  // 0x4
    GameCore::PlotCoord Location;  // 0x8
};

} // namespace GameCore::AI::Operation
