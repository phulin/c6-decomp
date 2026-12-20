#include "GameCore/AI/BehaviorTree/Streams.hpp"
#include "GameCore/Definitions/GetBuildingDefinitions.hpp"
#include "GameCore/Definition/CivicCollection.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Definitions/GetImprovementDefinitions.hpp"
#include "GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"

namespace GameCore::Definitions {
const Definition::CivicCollection& GetCivicDefinitions();
}

namespace Serialization {

using GameCore::AI::BehaviorTree::BehaviorTreePriority;

template<class Collection>
void WriteIndexToHash(OStream&, unsigned, const Collection&);
template<class Collection>
int ReadHashToIndex(IStream&, const Collection&);

// Linux XP2 RVA 0x26c36a0
template<class Enum>
void EnumToStream(OStream& out, const Enum& value) {
    out << static_cast<int>(value);
}

// Linux XP2 RVA 0x26c36c0
template<class Enum>
void EnumFromStream(IStream& in, Enum& value) {
    int raw;
    in >> raw;
    value = static_cast<Enum>(raw);
}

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
