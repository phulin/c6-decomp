#include "GameCore/Game/ReligionData.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2a15560
OStream& operator<<(OStream& stream, const GameCore::Game::ReligionData& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
