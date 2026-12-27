#include "GameCore/Game/Economic/Manager.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Economic/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x26463a0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_aPlayerControlledResources;
    stream << value.m_aResourceMonopolies;
    stream << value.m_aPlayerIndustries;
    stream << value.m_aPlayerCorporations;
    return stream;
}

// Linux XP2 RVA 0x2646400
IStream& operator>>(IStream& stream, GameCore::Game::Economic::Manager& value) {
    int version;
    stream >> version;
    stream >> value.m_aPlayerControlledResources;
    stream >> value.m_aResourceMonopolies;
    stream >> value.m_aPlayerIndustries;
    stream >> value.m_aPlayerCorporations;
    return stream;
}

} // namespace Serialization
