#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/River/Flood.cpp.h"

namespace Serialization {

static const int RiverFlood_CurrentVersion = 5;

// Linux XP2 RVA 0x2de3dd0
OStream& operator<<(OStream& stream, const GameCore::Map::River::Flood& value) {
    stream << RiverFlood_CurrentVersion;
    stream << value.m_iTurn;
    stream << value.m_iDuration;
    EnumToStream(stream, value.m_eSeverity);
    stream << value.m_bMitigated;
    return stream;
}

// Linux XP2 RVA 0x2de3e30
IStream& operator>>(IStream& stream, GameCore::Map::River::Flood& value) {
    int version;
    stream >> version;
    stream >> value.m_iTurn;
    ReadVersioned(stream, value.m_iDuration, version, 4, 1);
    EnumFromStream(stream, value.m_eSeverity);
    ReadVersioned(stream, value.m_bMitigated, version, 5, false);
    return stream;
}

} // namespace Serialization
