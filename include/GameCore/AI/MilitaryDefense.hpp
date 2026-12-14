#pragma once

#include "XP2/Types.hpp"
#include "Platform/Job.hpp"
#include <vector>

namespace GameCore::AI {

class MilitaryDefense : public Platform::Job {
    friend struct MilitaryOffTurnTest;
public:
    enum class DefenseType : int { INVALID = 0, CITY = 1, CHOKE = 2, NUM_TYPES = 3 };
    class Assignment;
    MilitaryDefense();
    MilitaryDefense(GameCore::AI::MilitaryDefense && other);
    GameCore::AI::MilitaryDefense & operator=(GameCore::AI::MilitaryDefense && other);
    ~MilitaryDefense() override;
    void Initialize(const GameCore::City::Instance * city);
    void Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion);
    // XP2 declaration 0x21466c0
    void Execute(const unsigned int threadId) override;
    void SetNeededDefenders(int num);
    // DWARF: bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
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
