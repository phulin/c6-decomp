#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Reconstruction/src/GameCore/AI/BehaviorTree/Streams.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/LinearBlock.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace GameCore::Definitions {
const Definition::CivicCollection& GetCivicDefinitions();
}

namespace Serialization {

using GameCore::AI::BehaviorTree::BehaviorTreePriority;

template<class Collection>
void WriteIndexToHash(OStream&, unsigned, const Collection&);
template<class Collection>
int ReadHashToIndex(IStream&, const Collection&);

// Linux XP2 template BehaviorTreePriority.write
// Linux XP2 RVA 0x26c3260
OStream& operator<<(OStream& out, const BehaviorTreePriority<GameCore::BuildingTypes>& value) {
    WriteIndexToHash(out, static_cast<unsigned>(value.Item), GameCore::Definitions::GetBuildingDefinitions());
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 template BehaviorTreePriority.read
// Linux XP2 RVA 0x26c32b0
IStream& operator>>(IStream& in, BehaviorTreePriority<GameCore::BuildingTypes>& value) {
    value.Item = static_cast<GameCore::BuildingTypes>(ReadHashToIndex(in, GameCore::Definitions::GetBuildingDefinitions()));
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

// Linux XP2 RVA 0x26c3300
OStream& operator<<(OStream& out, const BehaviorTreePriority<GameCore::CivicTypes>& value) {
    WriteIndexToHash(out, static_cast<unsigned>(value.Item), GameCore::Definitions::GetCivicDefinitions());
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 RVA 0x26c3350
IStream& operator>>(IStream& in, BehaviorTreePriority<GameCore::CivicTypes>& value) {
    value.Item = static_cast<GameCore::CivicTypes>(ReadHashToIndex(in, GameCore::Definitions::GetCivicDefinitions()));
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

// Linux XP2 RVA 0x26c33a0
OStream& operator<<(OStream& out, const BehaviorTreePriority<GameCore::DistrictTypes>& value) {
    WriteIndexToHash(out, static_cast<unsigned>(value.Item), GameCore::Definitions::GetDistrictDefinitions());
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 RVA 0x26c33f0
IStream& operator>>(IStream& in, BehaviorTreePriority<GameCore::DistrictTypes>& value) {
    value.Item = static_cast<GameCore::DistrictTypes>(ReadHashToIndex(in, GameCore::Definitions::GetDistrictDefinitions()));
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

// Linux XP2 RVA 0x26c3440
OStream& operator<<(OStream& out, const BehaviorTreePriority<GameCore::ImprovementTypes>& value) {
    WriteIndexToHash(out, static_cast<unsigned>(value.Item), GameCore::Definitions::GetImprovementDefinitions());
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 RVA 0x26c3490
IStream& operator>>(IStream& in, BehaviorTreePriority<GameCore::ImprovementTypes>& value) {
    value.Item = static_cast<GameCore::ImprovementTypes>(ReadHashToIndex(in, GameCore::Definitions::GetImprovementDefinitions()));
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

// Linux XP2 RVA 0x26c34e0
OStream& operator<<(OStream& out, const BehaviorTreePriority<GameCore::TechTypes>& value) {
    WriteIndexToHash(out, static_cast<unsigned>(value.Item), GameCore::Definitions::GetTechnologyDefinitions());
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 RVA 0x26c3530
IStream& operator>>(IStream& in, BehaviorTreePriority<GameCore::TechTypes>& value) {
    value.Item = static_cast<GameCore::TechTypes>(ReadHashToIndex(in, GameCore::Definitions::GetTechnologyDefinitions()));
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

// Linux XP2 RVA 0x26c3580
OStream& operator<<(OStream& out, const BehaviorTreePriority<GameCore::UnitTypes>& value) {
    WriteIndexToHash(out, static_cast<unsigned>(value.Item), GameCore::Definitions::GetUnitDefinitions());
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 RVA 0x26c35d0
IStream& operator>>(IStream& in, BehaviorTreePriority<GameCore::UnitTypes>& value) {
    value.Item = static_cast<GameCore::UnitTypes>(ReadHashToIndex(in, GameCore::Definitions::GetUnitDefinitions()));
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

// Linux XP2 RVA 0x26c3620
OStream& operator<<(OStream& out, const BehaviorTreePriority<unsigned>& value) {
    out << value.Item;
    out << value.NumTurns;
    EnumToStream(out, value.Priority);
    return out;
}

// Linux XP2 RVA 0x26c3660
IStream& operator>>(IStream& in, BehaviorTreePriority<unsigned>& value) {
    in >> value.Item;
    in >> value.NumTurns;
    EnumFromStream(in, value.Priority);
    return in;
}

} // namespace Serialization
