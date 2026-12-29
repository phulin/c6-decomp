#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Pathfinder.cpp.h"

namespace Serialization {

static const int CurrentVersion_Pathfinder = 1;

// Linux XP2 RVA 0x2a53b90
OStream& operator<<(OStream& stream, const GameCore::Pathfinder::ResultNode& value) {
    stream << CurrentVersion_Pathfinder;
    stream << value.m_xData1;
    stream << value.m_iData2;
    stream << value.m_iFlags;
    stream << value.m_iX;
    stream << value.m_iY;
    return stream;
}

// Linux XP2 RVA 0x2a53bf0
IStream& operator>>(IStream& stream, GameCore::Pathfinder::ResultNode& value) {
    int version;
    stream >> version;
    stream >> value.m_xData1;
    stream >> value.m_iData2;
    stream >> value.m_iFlags;
    stream >> value.m_iX;
    stream >> value.m_iY;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
