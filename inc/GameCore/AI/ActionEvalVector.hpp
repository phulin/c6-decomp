#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/DiplomaticActionHandler.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class ActionEvalVector; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::ActionEvalVector &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::ActionEvalVector &);
}

namespace GameCore::AI {

class ActionEvalVector : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::ActionEvalVector &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::ActionEvalVector &);
    using DiploActionVector = ::Types::Vector<GameCore::AI::DiplomaticActionHandler, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::DiplomaticActionHandler, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::DiplomaticActionHandler, ::Types::LinearAlloc::DefaultInline<GameCore::AI::DiplomaticActionHandler, 64, 1, 0> >::const_iterator;
    GameCore::AI::ActionEvalVector::DiploActionVector m_actions;
    bool m_isUpdated;
public:
    // XP2 declaration 0x2086380
    ActionEvalVector();
    // XP2 declaration 0x20863d0
    void Initialize(int numPlayers);
    // XP2 declaration 0x206d4d0
    void Uninitialize();
    // XP2 declaration 0x20863e0
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x206da20
    bool IsReady() const;
    // XP2 declaration 0x20825a0
    void ResetTurn();
    // XP2 declaration 0x2084460
    AutoVariableString toString() const;
    // XP2 declaration 0x206d490
    GameCore::AI::ActionEvalVector::iterator begin();
    GameCore::AI::ActionEvalVector::const_iterator begin() const;
    // XP2 declaration 0x206d4a0
    GameCore::AI::ActionEvalVector::iterator end();
    GameCore::AI::ActionEvalVector::const_iterator end() const;
    // XP2 declaration 0x206da00
    GameCore::AI::DiplomaticActionHandler & operator[](int i);
    // XP2 declaration 0x206d980
    const GameCore::AI::DiplomaticActionHandler & operator[](int i) const;
};

} // namespace GameCore::AI
