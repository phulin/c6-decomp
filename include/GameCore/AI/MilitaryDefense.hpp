#pragma once

#include "XP2/Types.hpp"
#include <vector>

namespace GameCore::AI {

// Native base: public Platform::Job
class MilitaryDefense {
public:
    enum class DefenseType : int { INVALID = 0, CITY = 1, CHOKE = 2, NUM_TYPES = 3 };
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
    void SetNeededDefenders(int num);
    // XP2 declaration 0x2159a50
    // DWARF: bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    // XP2 declaration 0x2159a60
    GameCore::IDType GetId() const;
private:
    const GameCore::Player::Instance * m_player;  // 0x28
    DefenseType m_type;  // 0x30
    GameCore::IDType m_subject;  // 0x34
    int m_desiredNumUnits;  // 0x38
    int m_currentNumUnits;  // 0x3c
    std::vector<GameCore::AI::MilitaryDefense::Assignment> m_assignments;  // 0x40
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

} // namespace GameCore::AI
