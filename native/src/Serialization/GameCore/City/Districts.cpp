#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2884a40
OStream& operator<<(OStream& stream, const GameCore::City::Districts& value) {
    GameCore::Definitions::GetDistrictDefinitions();
    stream << CurrentVersion;
    stream << value.m_kDistricts;
    stream << value.m_iExtraDistricts;
    return stream;
}

} // namespace Serialization
