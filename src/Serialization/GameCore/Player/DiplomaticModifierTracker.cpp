#include "String/BasicT.inl"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/DiplomaticModifierTracker.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_DiplomaticModifierTracker = 13;

// Linux XP2 RVA 0x2ada7c0
OStream& operator<<(OStream& stream, const GameCore::Player::DiplomaticModifierTracker& value) {
    stream << CurrentVersion_Player_DiplomaticModifierTracker;
    stream << value.m_isActive;
    stream << value.m_currentValue;
    stream << value.m_initialValue;
    stream << value.m_maxValue;
    stream << value.m_increment;
    stream << value.m_incrementTurns;
    stream << value.m_cooldownTurns;
    stream << value.m_accumulationTurnCount;
    stream << value.m_reduction;
    stream << value.m_modifierName;
    EnumToStream(stream, value.m_visibility);
    return stream;
}

// Linux XP2 RVA 0x2ada870
IStream& operator>>(IStream& stream, GameCore::Player::DiplomaticModifierTracker& value) {
    int version;
    stream >> version;
    stream >> value.m_isActive;
    stream >> value.m_currentValue;
    stream >> value.m_initialValue;
    stream >> value.m_maxValue;
    stream >> value.m_increment;
    stream >> value.m_incrementTurns;
    stream >> value.m_cooldownTurns;
    stream >> value.m_accumulationTurnCount;
    stream >> value.m_reduction;
    ReadVersioned(stream, value.m_modifierName, version, 2, "Unknown");
    EnumFromStream(stream, value.m_visibility);
    return stream;
}

} // namespace Serialization
