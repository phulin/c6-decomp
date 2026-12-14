#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI {

// Native base: public Platform::Job
class MilitaryDefense {
public:
    class Assignment;
    // XP2 declaration 0x2146480
    MilitaryDefense();
    // XP2 declaration 0x21464e0
    MilitaryDefense(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146560
    GameCore::AI::MilitaryDefense & operator=(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146610
    // XP2 declaration 0x2146640
    virtual ~MilitaryDefense();
    // XP2 declaration 0x2146660
    void Initialize(const GameCore::City::Instance * city);
    // XP2 declaration 0x21466a0
    void Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion);
    // XP2 declaration 0x21466c0
    virtual void Execute(const unsigned int threadId);
    // XP2 declaration 0x214f290
    void SetNeededDefenders(int num);
    // XP2 declaration 0x2159a50
    // DWARF: bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    bool IsType(xp2::Type<"GameCore::AI::MilitaryDefense::DefenseType"> defType) const;
    // XP2 declaration 0x2159a60
    GameCore::IDType GetId() const;
private:
    const GameCore::Player::Instance * m_player;  // 0x28
    xp2::Type<"GameCore::AI::MilitaryDefense::DefenseType"> m_type;  // 0x30
    GameCore::IDType m_subject;  // 0x34
    int m_desiredNumUnits;  // 0x38
    int m_currentNumUnits;  // 0x3c
    xp2::Type<"Types::Vector<GameCore::AI::MilitaryDefense::Assignment, Types::LinearAlloc::Default<1, 0> >"> m_assignments;  // 0x40
};

class MilitaryDefense::Assignment {
public:
    // XP2 declaration 0x214fd80
    Assignment(MilitaryDefense::Assignment &&);
    // XP2 declaration 0x214fe20
    Assignment();
private:
    GameCore::PlotCoord Location;  // 0x0
    GameCore::IDType AssignedUnit;  // 0x8
};

} // namespace xp2::GameCore::AI
