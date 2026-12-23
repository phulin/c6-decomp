#include "GameCore/AI/Operation/OperationDef.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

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

} // namespace Serialization
