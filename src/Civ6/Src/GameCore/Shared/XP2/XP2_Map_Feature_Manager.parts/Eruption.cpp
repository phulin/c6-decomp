#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Feature/Eruption.cpp.h"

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

namespace Serialization {

// Linux XP2 RVA 0x2dd1cb0
IStream& operator>>(IStream& stream, GameCore::Map::Feature::Eruption& value) {
    int version;
    stream >> version;
    stream >> value.m_iTurn;
    ReadVersioned(stream, value.m_iDuration, version, 7, 0);
    EnumFromStream(stream, value.m_eSeverity);
    return stream;
}

} // namespace Serialization
