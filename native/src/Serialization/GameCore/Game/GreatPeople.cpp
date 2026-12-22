#include "GameCore/Game/GreatPeople.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 5;

// Linux XP2 RVA 0x29cdd50
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::TimelineEntry& value) {
    stream << CurrentVersion;
    stream << value.m_eIndividual;
    stream << value.m_eClass;
    stream << value.m_eEra;
    stream << value.m_iCost;
    stream << value.m_eClaimant;
    stream << value.m_iTurnGranted;
    return stream;
}

// Linux XP2 RVA 0x29cddc0
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::TimelineEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eClass;
    stream >> value.m_eEra;
    stream >> value.m_iCost;
    stream >> value.m_eClaimant;
    ReadVersioned(stream, value.m_iTurnGranted, version, 3, -1);
    return stream;
}

} // namespace Serialization
