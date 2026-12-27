#include "Types/Vector.inl"
#include "GameCore/Congress/Discussion.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Congress/Discussion.cpp.h"

namespace Serialization {

static const int CongressDiscussionCurrentVersion = 6;

// Linux XP2 RVA 0x2c49a10
OStream& operator<<(OStream& stream, const GameCore::Congress::Discussion& value) {
    stream << CongressDiscussionCurrentVersion;
    stream << value.eTargetItem;
    stream << value.iPlayerVotes;
    stream << value.eProposingPlayer;
    stream << value.eDiscussionPoint;
    stream << value.vPossibleDiscussions;
    stream << value.ePassed;
    stream << value.iActivatedTurn;
    return stream;
}

// Linux XP2 RVA 0x2c49aa0
IStream& operator>>(IStream& stream, GameCore::Congress::Discussion& value) {
    int version;
    stream >> version;
    ReadVersioned(stream, value.eTargetItem, version, 1, static_cast<GameCore::PlayerTypes>(-1));
    if (version <= 2) {
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> oldDiscussions;
        stream >> oldDiscussions;
    }
    ReadVersioned(stream, value.iPlayerVotes, version, 3, value.iPlayerVotes);
    ReadVersioned(stream, value.eProposingPlayer, version, 1, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.eDiscussionPoint, version, 1, static_cast<GameCore::DiscussionTypes>(-1));
    value.vPossibleDiscussions.clear();
    ReadVersioned(stream, value.vPossibleDiscussions, version, 1, value.vPossibleDiscussions);
    if ((version | 1) == 5) {
        bool passed;
        stream >> passed;
        value.ePassed = passed ? 1 : -1;
    }
    ReadVersioned(stream, value.ePassed, version, 6, true);
    ReadVersioned(stream, value.iActivatedTurn, version, 5, -1);
    return stream;
}

} // namespace Serialization
