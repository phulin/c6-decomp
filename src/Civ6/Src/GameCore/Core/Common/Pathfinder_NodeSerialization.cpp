#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2a53b90
OStream& operator<<(OStream& stream, const GameCore::Pathfinder::ResultNode& value) {
    stream << CurrentVersion;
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

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Pair.h"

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
