#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class Move; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/MoveListType.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class MoveList; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::MoveList &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::MoveList &);
}

namespace GameCore::AI {

class MoveList {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::MoveList &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::MoveList &);
    using MoveTypeList = ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0> >;
    using iterator = ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0> >::iterator;
    using const_iterator = ::Types::Vector<GameCore::AI::Move, ::Types::LinearAlloc::Default<1, 0> >::const_iterator;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_baseMoves;
    GameCore::AI::MoveList::MoveTypeList m_moves;
public:
    // XP2 declaration 0x215a610
    MoveList() = default;
    // XP2 declaration 0x215a640
    ~MoveList();
    // XP2 declaration 0x215a670
    void Initialize(const char * leaderName, GameCore::CivilizationTypes civ, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty);
    // XP2 declaration 0x215a6f0
    void Modify(GameCore::AgendaTypes agenda, GameCore::AI::MoveListType listType, GameCore::HandicapTypes difficulty);
    // XP2 declaration 0x215a750
    void Update();
    // XP2 declaration 0x215aab0
    GameCore::AI::MoveList::iterator begin();
    // XP2 declaration 0x213c980
    GameCore::AI::MoveList::const_iterator begin() const;
    // XP2 declaration 0x215aac0
    GameCore::AI::MoveList::iterator end();
    // XP2 declaration 0x213c990
    GameCore::AI::MoveList::const_iterator end() const;
    // XP2 declaration 0x215a530
    AutoVariableString toString() const;
private:
    // XP2 declaration 0x215a870
    void Init(int numFlavors);
};

} // namespace GameCore::AI
