#include "GameCore/Map/Feature/Volcano.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int Volcano_CurrentVersion = 5;

// Linux XP2 RVA 0x2dd1d20
OStream& operator<<(OStream& stream, const GameCore::Map::Feature::Volcano& value) {
    stream << Volcano_CurrentVersion;
    stream << value.m_eVolcano;
    stream << value.m_iPlotIndex;
    stream << value.m_uiDiscoveringCivHash;
    stream << value.m_iTurnActive;
    stream << value.m_szCustomName;
    stream << value.m_aEruptions;
    stream << value.m_affectedPlots;
    stream << value.m_eruptionChanceBySeverity;
    stream << value.m_eruptionPeriodsBySeverity;
    return stream;
}

} // namespace Serialization
