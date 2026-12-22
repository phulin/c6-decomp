#include "GameCore/Map/Feature/Eruption.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int Eruption_CurrentVersion = 7;

// Linux XP2 RVA 0x2dd1c60
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Eruption& value) {
    stream << Eruption_CurrentVersion;
    stream << value.m_iTurn;
    stream << value.m_iDuration;
    EnumToStream(stream, value.m_eSeverity);
    return stream;
}

} // namespace Serialization
