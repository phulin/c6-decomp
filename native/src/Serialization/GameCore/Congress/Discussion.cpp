#include "GameCore/Congress/Discussion.hpp"
#include "Serialization/FieldStreams.inl"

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

} // namespace Serialization
