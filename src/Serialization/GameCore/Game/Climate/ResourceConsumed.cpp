#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Climate/ResourceConsumed.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Climate_ResourceConsumed = 28;

// Linux XP2 RVA 0x2966f40
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::ResourceConsumed& value) {
    stream << CurrentVersion_Game_Climate_ResourceConsumed;
    EnumToStream(stream, value.m_ePlayer);
    stream << value.m_eResource;
    stream << value.m_xAmount;
    stream << value.m_xLastTurnAmount;
    stream << value.m_xRawAmount;
    stream << value.m_xRawLastTurnAmount;
    return stream;
}

// Linux XP2 RVA 0x2966fb0
IStream& operator>>(IStream& stream, GameCore::Game::Climate::ResourceConsumed& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.m_ePlayer);
    if (version >= 16) stream >> value.m_eResource;
    else EnumFromStream(stream, value.m_eResource);
    if (version >= 23) {
        stream >> value.m_xAmount;
    } else {
        int amount;
        stream >> amount;
        value.m_xAmount = amount;
    }
    if (version >= 23) {
        stream >> value.m_xLastTurnAmount;
    } else if (version < 19) {
        value.m_xLastTurnAmount = 0;
    } else {
        int lastAmount;
        stream >> lastAmount;
        value.m_xLastTurnAmount = lastAmount;
    }
    if (version >= 28) {
        stream >> value.m_xRawAmount;
        stream >> value.m_xRawLastTurnAmount;
    } else {
        value.m_xRawAmount = value.m_xAmount;
        value.m_xRawLastTurnAmount = value.m_xLastTurnAmount;
    }
    return stream;
}

} // namespace Serialization
