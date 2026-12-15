#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "Platform/Job.hpp"
#include "Types/Vector.hpp"
#include "XP2/Types.hpp"
#include "Serialization/DiplomaticStream.hpp"

namespace Types::LinearAlloc {
template<>
struct DefaultInlineStatic<GameCore::AI::DiplomaticActionHandler, 64, Platform::StaticHeapAllocator<1, 0>> {
    static constexpr unsigned inline_capacity = 64;
    GameCore::AI::DiplomaticActionHandler* inline_data() {
        void* storage = m_aInlineBuffer;
        std::size_t room = sizeof(m_aInlineBuffer);
        using Action = GameCore::AI::DiplomaticActionHandler;
        static_assert(sizeof(Action) * inline_capacity + 16 <= sizeof(m_aInlineBuffer));
        return static_cast<Action*>(std::align(16, sizeof(Action) * inline_capacity, storage, room));
    }
private:
    // XP2 DWARF member 0x006ab234 includes the inline allocation alignment allowance.
    unsigned char m_aInlineBuffer[8720];
};
} // namespace Types::LinearAlloc

namespace GameCore::AI {

class ActionEvalVector : public Platform::Job {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const ActionEvalVector&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, ActionEvalVector&);
    using DiploActionVector = ::Types::InlineVector<DiplomaticActionHandler, 64>;
    using iterator = DiploActionVector::iterator;
public:
    // DWARF: GameCore::AI::ActionEvalVector::iterator begin();
    iterator begin();
    // DWARF: GameCore::AI::ActionEvalVector::iterator end();
    iterator end();
    void Uninitialize();
    const GameCore::AI::DiplomaticActionHandler & operator[](int i) const;
    GameCore::AI::DiplomaticActionHandler & operator[](int i);
    bool IsReady() const;
    ~ActionEvalVector() override;
    // XP2 declaration 0x20757a0
    GameCore::AI::ActionEvalVector & operator=(GameCore::AI::ActionEvalVector &&);
    void ResetTurn();
    // XP2 declaration 0x2084460
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    ActionEvalVector();
    void Initialize(int numPlayers);
    void Execute(const uint32_t nThreadID) override;
private:
    DiploActionVector m_actions;  // 0x28
    bool m_isUpdated = false;  // 0x2250
};

} // namespace GameCore::AI
