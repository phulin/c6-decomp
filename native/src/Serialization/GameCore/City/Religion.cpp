#include "GameCore/City/ReligionInCity.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 5;

// Linux XP2 RVA 0x28c2810
OStream& operator<<(OStream& stream, const GameCore::City::ReligionInCity& value) {
    stream << CurrentVersion;
    stream << value.m_eReligion;
    stream << value.m_iFollowers;
    stream << value.m_xPressure;
    stream << value.m_bInitiationBonusPaid;
    return stream;
}

} // namespace Serialization
