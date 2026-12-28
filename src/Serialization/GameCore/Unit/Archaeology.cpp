#include "GameCore/Unit/Archaeology.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/Archaeology.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Archaeology = 4;

// Linux XP2 RVA 0x2c11e30
OStream& operator<<(OStream& stream, const GameCore::Unit::Archaeology& value) {
    stream << CurrentVersion_Unit_Archaeology;
    stream << value.m_kVariants.m_kHomeCityID;
    stream << value.m_kVariants.m_eHomeBuilding;
    stream << value.m_kVariants.m_iArtifactIndex;
    stream << value.m_kVariants.m_iGreatWorkIndex;
    stream << value.m_kVariants.m_bCanExtractSeaArtifacts;
    stream << value.m_kVariants.m_bChoosingArtifact;
    return stream;
}

// Linux XP2 RVA 0x2c11ea0
IStream& operator>>(IStream& stream, GameCore::Unit::Archaeology& value) {
    int version;
    stream >> version;
    auto& fields = value.m_kVariants;
    stream >> fields.m_kHomeCityID;
    stream >> fields.m_eHomeBuilding;
    stream >> fields.m_iArtifactIndex;
    if (version == 3) {
        GameCore::PlayerTypes oldPlayer;
        stream >> oldPlayer;
    }
    ReadVersioned(stream, fields.m_iGreatWorkIndex, version, 2,
                  GameCore::GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM);
    stream >> fields.m_bCanExtractSeaArtifacts;
    ReadVersioned(stream, fields.m_bChoosingArtifact, version, 3, false);
    if (fields.m_kHomeCityID != ~0u) value.SetHomeCityCallback();
    return stream;
}

} // namespace Serialization
