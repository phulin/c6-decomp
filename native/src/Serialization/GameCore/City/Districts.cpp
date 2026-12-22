#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Types/Vector.inl"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"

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

// Linux XP2 RVA 0x2884a90
IStream& operator>>(IStream& stream, GameCore::City::Districts& value) {
    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    value.InitializeLists();

    int version;
    stream >> version;
    stream >> value.m_kDistricts;
    ReadVersioned(stream, value.m_iExtraDistricts, version, 2, 0);

    if (version == 3) {
        Types::Vector<bool, Types::LinearAlloc::Default<1, 0>> pillaged;
        const auto districtCount =
            GameCore::Definitions::GetDistrictDefinitions().GetCount();
        pillaged.clear();
        pillaged.resize(districtCount, false);
        ReadIndexHashArrayVersioned(stream, pillaged.begin(), definitions,
                                    version, 3, false);

        auto& districts = value.EditPlayer().EditDistricts();
        auto districtID = value.m_kDistricts.begin();
        if (districtID != value.m_kDistricts.end()) {
            do {
                auto* district = districts.Find(*districtID);
                if (district) {
                    const auto type = static_cast<std::size_t>(district->GetType());
                    district->SetPillaged(pillaged[type]);
                }
                ++districtID;
            } while (districtID != value.m_kDistricts.end());
        }
    }
    return stream;
}

} // namespace Serialization
