#include "GameCore/Game/ReligionData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/ReligionData.cpp.h"

#include <algorithm>

namespace GameCore {

// XP2 instantiates std::remove<Enum*, int> for these scoped IDs. The
// comparisons at 0x2a186b0, 0x2a18760 and 0x2a18870 compare signed IDs.
static constexpr bool operator==(BeliefTypes id, int value) { return static_cast<int>(id) == value; }
static constexpr bool operator==(BuildingTypes id, int value) { return static_cast<int>(id) == value; }
static constexpr bool operator==(UnitTypes id, int value) { return static_cast<int>(id) == value; }

} // namespace GameCore

namespace Serialization {

static const int CurrentVersion_Game_ReligionData = 7;

// Linux XP2 RVA 0x2a15560
OStream& operator<<(OStream& stream, const GameCore::Game::ReligionData& value) {
    stream << CurrentVersion_Game_ReligionData;
    stream << value.m_eReligion;
    stream << value.m_eFounder;
    stream << value.m_iTurnFounded;
    stream << value.m_kHolyCityCoord;
    stream << value.m_szCustomName;
    stream << value.m_Beliefs;
    stream << value.m_BuildingsEnabled;
    stream << value.m_UnitsEnabled;
    stream << value.m_iAnyoneCondemnsFavor;
    stream << value.m_bCondemnProhibited;
    stream << value.m_bAutoSpreadsToNewCities;
    stream << value.m_bAwardsEnvoy;
    stream << value.m_iAwardsEnvoyReligiousPressure;
    return stream;
}

// Linux XP2 RVA 0x2a17670
// Linux XP2 RVA 0x2a176c0
// Linux XP2 RVA 0x2a17710
template<class Container>
void RemoveNullTypes(Container& values) {
    values.erase(std::remove(values.begin(), values.end(), -1), values.end());
}

// Linux XP2 RVA 0x2a15630
IStream& operator>>(IStream& stream, GameCore::Game::ReligionData& value) {
    int version;
    stream >> version;
    stream >> value.m_eReligion;
    stream >> value.m_eFounder;
    stream >> value.m_iTurnFounded;
    stream >> value.m_kHolyCityCoord;
    stream >> value.m_szCustomName;
    stream >> value.m_Beliefs;
    stream >> value.m_BuildingsEnabled;
    RemoveNullTypes(value.m_Beliefs);
    RemoveNullTypes(value.m_BuildingsEnabled);
    if (version >= 2) {
        stream >> value.m_UnitsEnabled;
        RemoveNullTypes(value.m_UnitsEnabled);
    }
    ReadVersioned(stream, value.m_iAnyoneCondemnsFavor, version, 6, 0);
    ReadVersioned(stream, value.m_bCondemnProhibited, version, 7, false);
    ReadVersioned(stream, value.m_bAutoSpreadsToNewCities, version, 3, false);
    ReadVersioned(stream, value.m_bAwardsEnvoy, version, 4, false);
    ReadVersioned(stream, value.m_iAwardsEnvoyReligiousPressure, version, 5, 0);
    return stream;
}

} // namespace Serialization
