#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Feature/NaturalWonderVolcano.cpp.h"

namespace Serialization {

static const int NaturalWonderVolcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd20b0
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::NaturalWonderVolcano& value) {
    stream << NaturalWonderVolcano_CurrentVersion;
    stream << value.m_eNaturalWonderVolcano;
    stream << value.m_aPlotIndices;
    stream << value.m_aEruptions;
    return stream;
}

// Linux XP2 RVA 0x2dd2100
IStream& operator>>(IStream& stream, GameCore::Map::Feature::NaturalWonderVolcano& value) {
    int version;
    stream >> version;
    stream >> value.m_eNaturalWonderVolcano;
    stream >> value.m_aPlotIndices;
    stream >> value.m_aEruptions;
    return stream;
}

} // namespace Serialization
