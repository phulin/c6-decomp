#include "FixedPointT.inl"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "GameCore/Pathfinder/ResultNodeArray.hpp"
#include "Serialization/Sequence.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/Pathfinder/ResultNodeArray.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2a53c50
OStream& operator<<(OStream& stream, const GameCore::Pathfinder::ResultNodeArray& value) {
    using Writer = SerializeFromSequenceContainer<const GameCore::Pathfinder::ResultNode,
                                                 const GameCore::Pathfinder::ResultNodeArray>;
    eastl::for_each(value.begin(), value.end(), Writer(stream, value));
    return stream;
}

// Linux XP2 RVA 0x2a53cb0
IStream& operator>>(IStream& stream, GameCore::Pathfinder::ResultNodeArray& value) {
    SerializeToSequenceContainer<GameCore::Pathfinder::ResultNode>(stream, value);
    return stream;
}

} // namespace Serialization
