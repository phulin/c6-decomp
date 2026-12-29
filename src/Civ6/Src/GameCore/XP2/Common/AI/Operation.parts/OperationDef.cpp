#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Operation/OperationDef.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x215be50
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationDef& value) {
    const unsigned int version = 7;
    stream << version;
    stream << value.OpName;
    stream << value.NameHash;
    EnumToStream(stream, value.TargetType);
    stream << value.TargetParameter;
    stream << value.UpdateTeamPoints;
    stream << value.OpType;
    stream << value.BehaviorTreeName;
    EnumToStream(stream, value.Priority);
    stream << value.Teams;
    stream << value.MaxDistInRegion;
    stream << value.MaxDistInArea;
    stream << value.MaxDistInWorld;
    stream << value.MaxTargetStrength;
    stream << value.MaxTargetDefense;
    stream << value.MinOddsOfSuccess;
    stream << value.SelfStart;
    stream << value.MustBeAtWar;
    stream << value.MustHaveNukes;
    stream << value.MustHaveMinUnits;
    stream << value.EnemyType;
    stream << value.TargetLuaScript;
    stream << value.ActiveEmergency;
    return stream;
}

// Linux XP2 RVA 0x215bf90
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationDef& value) {
    unsigned int version;
    stream >> version;
    stream >> value.OpName;
    stream >> value.NameHash;
    EnumFromStream(stream, value.TargetType);
    stream >> value.TargetParameter;
    ReadVersioned(stream, value.UpdateTeamPoints, version, 2, true);
    stream >> value.OpType;
    stream >> value.BehaviorTreeName;
    EnumFromStream(stream, value.Priority);
    stream >> value.Teams;
    stream >> value.MaxDistInRegion;
    stream >> value.MaxDistInArea;
    stream >> value.MaxDistInWorld;
    stream >> value.MaxTargetStrength;
    stream >> value.MaxTargetDefense;
    stream >> value.MinOddsOfSuccess;
    stream >> value.SelfStart;
    ReadVersioned(stream, value.MustBeAtWar, version, 3, false);
    ReadVersioned(stream, value.MustHaveNukes, version, 3, false);
    ReadVersioned(stream, value.MustHaveMinUnits, version, 5, -1);
    ReadVersioned(stream, value.EnemyType, version, 4, "NONE");
    ReadVersioned(stream, value.TargetLuaScript, version, 6, "");
    ReadVersioned(stream, value.ActiveEmergency, version, 7, "");
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Operation/OperationTarget.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x215c180
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationTarget& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.Enemy;
    EnumToStream(stream, value.TargetType);
    stream << value.Location;
    stream << value.Rally;
    stream << value.TargetId;
    return stream;
}

// Linux XP2 RVA 0x215c1f0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationTarget& value) {
    unsigned int version;
    stream >> version;
    stream >> value.Enemy;
    EnumFromStream(stream, value.TargetType);
    stream >> value.Location;
    stream >> value.Rally;
    stream >> value.TargetId;
    return stream;
}

} // namespace Serialization
