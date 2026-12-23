#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x211e990
OStream& operator<<(OStream& stream, const GameCore::AI::CityPlanner& value) {
    const unsigned int version = 2;
    stream << version;
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_expansionScore;
    stream << value.m_turnsSinceCityFounding;
    return stream;
}

} // namespace Serialization
