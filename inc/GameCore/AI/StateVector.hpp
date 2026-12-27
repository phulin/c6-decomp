#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/DiplomaticState.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class StateVector; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::StateVector &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::StateVector &);
}

namespace GameCore::AI {

class StateVector : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::StateVector &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::StateVector &);
    using DiploStateVector = ::Types::Vector<GameCore::AI::DiplomaticState, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::DiplomaticState, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::DiplomaticState, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticState, 64, 1, 0> >::const_iterator;
    GameCore::AI::StateVector::DiploStateVector m_states;
    bool m_isUpdated;
public:
    // XP2 declaration 0x2096650
    StateVector();
    // XP2 declaration 0x20966a0
    void Initialize(int numPlayers);
    // XP2 declaration 0x206d4b0
    void Uninitialize();
    // XP2 declaration 0x20966b0
    virtual void Execute(const uint32 nThreadID);
    bool IsReady() const;
    // XP2 declaration 0x2082590
    void ResetTurn();
    // XP2 declaration 0x20953b0
    AutoVariableString toString() const;
    // XP2 declaration 0x206c510
    GameCore::AI::StateVector::iterator begin();
    GameCore::AI::StateVector::const_iterator begin() const;
    // XP2 declaration 0x206c520
    GameCore::AI::StateVector::iterator end();
    GameCore::AI::StateVector::const_iterator end() const;
    // XP2 declaration 0x206d450
    GameCore::AI::DiplomaticState & operator[](int i);
    // XP2 declaration 0x206d930
    const GameCore::AI::DiplomaticState & operator[](int i) const;
};

} // namespace GameCore::AI
