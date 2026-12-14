#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace Types::LinearAlloc {
template<>
struct DefaultInlineStatic<GameCore::AI::DiplomaticActionHandler, 64, Platform::StaticHeapAllocator<1, 0>> {
private:
    // XP2 DWARF member 0x006ab234 includes the inline allocation alignment allowance.
    unsigned char m_aInlineBuffer[8720];
};
} // namespace Types::LinearAlloc

namespace GameCore::AI {

// Native base: public Platform::Job
class ActionEvalVector {
    using DiploActionVector = ::Types::InlineVector<DiplomaticActionHandler, 64>;
    using iterator = DiploActionVector::iterator;
public:
    // XP2 declaration 0x206d490
    // DWARF: GameCore::AI::ActionEvalVector::iterator begin();
    iterator begin();
    // XP2 declaration 0x206d4a0
    // DWARF: GameCore::AI::ActionEvalVector::iterator end();
    iterator end();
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
    DiploActionVector m_actions;  // 0x28
    bool m_isUpdated;  // 0x2250
};

} // namespace GameCore::AI
