#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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
