#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

// Native base: public Platform::Job
class ActionEvalVector {
public:
    // XP2 declaration 0x206d490
    // DWARF: GameCore::AI::ActionEvalVector::iterator begin();
    xp2::Type<"GameCore::AI::ActionEvalVector::iterator"> begin();
    // XP2 declaration 0x206d4a0
    // DWARF: GameCore::AI::ActionEvalVector::iterator end();
    xp2::Type<"GameCore::AI::ActionEvalVector::iterator"> end();
    // XP2 declaration 0x206d4d0
    void Uninitialize();
    // XP2 declaration 0x206d980
    const GameCore::AI::DiplomaticActionHandler & operator[](int i) const;
    // XP2 declaration 0x206da00
    GameCore::AI::DiplomaticActionHandler & operator[](int i);
    // XP2 declaration 0x206da20
    bool IsReady() const;
    // XP2 declaration 0x20756c0
    // XP2 declaration 0x208ec90
    virtual ~ActionEvalVector();
    // XP2 declaration 0x20757a0
    GameCore::AI::ActionEvalVector & operator=(GameCore::AI::ActionEvalVector &&);
    // XP2 declaration 0x20825a0
    void ResetTurn();
    // XP2 declaration 0x2084460
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2086380
    ActionEvalVector();
    // XP2 declaration 0x20863d0
    void Initialize(int numPlayers);
    // XP2 declaration 0x20863e0
    virtual void Execute(const uint32_t nThreadID);
private:
    xp2::Type<"GameCore::AI::ActionEvalVector::DiploActionVector"> m_actions;  // 0x28
    bool m_isUpdated;  // 0x2250
};

} // namespace GameCore::AI
