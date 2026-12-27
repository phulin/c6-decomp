#include "FixedPointT.inl"
#include "GameCore/AI/DiplomaticState.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/AI/DiplomaticState.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2094c40
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticState& value) {
    const unsigned int version = 5;
    stream << version;
    EnumToStream(stream, value.m_owner);
    EnumToStream(stream, value.m_opponent);
    stream << value.m_stateName;
    stream << value.m_isUpdating;
    stream << value.m_isActive;
    stream << value.m_hasChangedState;
    stream << value.m_diplomaticBonus;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_stateIndex),
                     GameCore::Definitions::GetDiplomaticStateDefinitions());
    stream << value.m_allowedActions;
    stream << value.m_responseActions;
    stream << value.m_desiredActions;
    stream << value.m_transitions;
    stream << value.m_triggers;
    return stream;
}

// Linux XP2 RVA 0x2094d20
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticState& value) {
    unsigned int version;
    stream >> version;
    EnumFromStream(stream, value.m_owner);
    EnumFromStream(stream, value.m_opponent);
    stream >> value.m_stateName;
    stream >> value.m_isUpdating;
    stream >> value.m_isActive;
    ReadVersioned(stream, value.m_hasChangedState, version, 3, false);
    ReadVersioned(stream, value.m_diplomaticBonus, version, 2, GameCore::FixedPoint(0));
    value.m_stateIndex = ReadHashToIndex(stream, GameCore::Definitions::GetDiplomaticStateDefinitions());
    stream >> value.m_allowedActions;
    ReadVersioned(stream, value.m_responseActions, version, 5, value.m_responseActions);
    stream >> value.m_desiredActions;
    ReadVersioned(stream, value.m_transitions, version, 4, value.m_transitions);
    ReadVersioned(stream, value.m_triggers, version, 4, value.m_triggers);
    if (version <= 4 && value.m_opponent != GameCore::PlayerTypes(-1)) {
        value.ChangeState(value.m_stateIndex, true);
    }
    return stream;
}

} // namespace Serialization
