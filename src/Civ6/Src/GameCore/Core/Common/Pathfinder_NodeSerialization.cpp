#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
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
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"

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
