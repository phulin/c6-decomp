#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace Types::LinearAlloc {
template<>
struct DefaultInlineStatic<GameCore::AI::DiplomaticState, 64, Platform::StaticHeapAllocator<1, 0>> {
private:
    // XP2 DWARF member 0x006ab36e includes the inline allocation alignment allowance.
    unsigned char m_aInlineBuffer[12816];
};
} // namespace Types::LinearAlloc

namespace GameCore::AI {

// Native base: public Platform::Job
class StateVector {
    using DiploStateVector = ::Types::InlineVector<DiplomaticState, 64>;
    using iterator = DiploStateVector::iterator;
public:
    // XP2 declaration 0x206c510
    // DWARF: GameCore::AI::StateVector::iterator begin();
    iterator begin();
    // XP2 declaration 0x206c520
    // DWARF: GameCore::AI::StateVector::iterator end();
    iterator end();
    // XP2 declaration 0x206d450
    GameCore::AI::DiplomaticState & operator[](int i);
    // XP2 declaration 0x206d4b0
    void Uninitialize();
    // XP2 declaration 0x206d930
    const GameCore::AI::DiplomaticState & operator[](int i) const;
    // XP2 declaration 0x2076640
    // XP2 declaration 0x20974c0
    virtual ~StateVector();
    // XP2 declaration 0x2076720
    GameCore::AI::StateVector & operator=(GameCore::AI::StateVector &&);
    // XP2 declaration 0x2082590
    void ResetTurn();
    // XP2 declaration 0x20953b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2096650
    StateVector();
    // XP2 declaration 0x20966a0
    void Initialize(int numPlayers);
    // XP2 declaration 0x20966b0
    virtual void Execute(const uint32_t nThreadID);
private:
    DiploStateVector m_states;  // 0x28
    bool m_isUpdated;  // 0x3250
};

} // namespace GameCore::AI
