#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Feature/Ice.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Feature/Ice.cpp.h"

namespace Serialization {

static const int Ice_CurrentVersion = 2;

// Linux XP2 RVA 0x2dd1bc0
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Ice& value) {
    stream << Ice_CurrentVersion;
    stream << value.m_iPlotIndex;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_eIceLossEvent), GameCore::Definitions::GetRandomEventDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2dd1c00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Ice& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    if (version == 1) {
        stream >> value.m_eIceLossEvent;
    } else {
        value.m_eIceLossEvent = static_cast<GameCore::RandomEventTypes>(
            ReadHashToIndex(stream, GameCore::Definitions::GetRandomEventDefinitions()));
    }
    return stream;
}

} // namespace Serialization
