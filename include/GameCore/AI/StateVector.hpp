#pragma once

#include "AutoVariableString.hpp"
#include "Types/Vector.hpp"
#include "GameCore/AI/DiplomaticState.hpp"
#include "Platform/Job.hpp"
#include "XP2/Types.hpp"
#include "Serialization/DiplomaticStream.hpp"

namespace Types::LinearAlloc {
template<>
struct DefaultInlineStatic<GameCore::AI::DiplomaticState, 64, Platform::StaticHeapAllocator<1, 0>> {
    static constexpr unsigned inline_capacity = 64;
    GameCore::AI::DiplomaticState* inline_data() {
        void* storage = m_aInlineBuffer;
        std::size_t room = sizeof(m_aInlineBuffer);
        static_assert(sizeof(GameCore::AI::DiplomaticState) * inline_capacity + 16 <= sizeof(m_aInlineBuffer));
        return static_cast<GameCore::AI::DiplomaticState*>(
            std::align(16, sizeof(GameCore::AI::DiplomaticState) * inline_capacity, storage, room));
    }
private:
    // XP2 DWARF member 0x006ab36e includes the inline allocation alignment allowance.
    unsigned char m_aInlineBuffer[12816];
};
} // namespace Types::LinearAlloc

namespace GameCore::AI {

class StateVector : public Platform::Job {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const StateVector&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, StateVector&);
    using DiploStateVector = ::Types::InlineVector<DiplomaticState, 64>;
    using iterator = DiploStateVector::iterator;
public:
    // DWARF: GameCore::AI::StateVector::iterator begin();
    iterator begin();
    // DWARF: GameCore::AI::StateVector::iterator end();
    iterator end();
    GameCore::AI::DiplomaticState & operator[](int i);
    void Uninitialize();
    const GameCore::AI::DiplomaticState & operator[](int i) const;
    ~StateVector() override;
    // XP2 declaration 0x2076720
    GameCore::AI::StateVector & operator=(GameCore::AI::StateVector &&);
    void ResetTurn();
    // XP2 declaration 0x20953b0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    StateVector();
    void Initialize(int numPlayers);
    void Execute(const uint32_t nThreadID) override;
    unsigned size() const;
private:
    DiploStateVector m_states;  // 0x28
    bool m_isUpdated = false;  // 0x3250
};

} // namespace GameCore::AI
