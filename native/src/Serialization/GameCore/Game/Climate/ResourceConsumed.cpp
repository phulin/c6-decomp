#include "GameCore/Game/Climate/ResourceConsumed.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 28;

// Linux XP2 RVA 0x2966f40
OStream& operator<<(OStream& stream, const GameCore::Game::Climate::ResourceConsumed& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.m_ePlayer);
    stream << value.m_eResource;
    stream << value.m_xAmount;
    stream << value.m_xLastTurnAmount;
    stream << value.m_xRawAmount;
    stream << value.m_xRawLastTurnAmount;
    return stream;
}

} // namespace Serialization
