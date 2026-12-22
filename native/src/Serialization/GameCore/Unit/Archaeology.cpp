#include "GameCore/Unit/Archaeology.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2c11e30
OStream& operator<<(OStream& stream, const GameCore::Unit::Archaeology& value) {
    stream << CurrentVersion;
    stream << value.m_kVariants.m_kHomeCityID;
    stream << value.m_kVariants.m_eHomeBuilding;
    stream << value.m_kVariants.m_iArtifactIndex;
    stream << value.m_kVariants.m_iGreatWorkIndex;
    stream << value.m_kVariants.m_bCanExtractSeaArtifacts;
    stream << value.m_kVariants.m_bChoosingArtifact;
    return stream;
}

} // namespace Serialization
