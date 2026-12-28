#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/Districts.cpp.h"

// The legacy pillage migration uses the shared boolean vector subscript.
extern template bool& Types::Vector<bool, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace Serialization {

static const int CurrentVersion_City_Districts = 4;

// Linux XP2 RVA 0x2884a40
OStream& operator<<(OStream& stream, const GameCore::City::Districts& value) {
    GameCore::Definitions::GetDistrictDefinitions();
    stream << CurrentVersion_City_Districts;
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
        const int districtCount =
            GameCore::Definitions::GetDistrictDefinitions().GetCount();
        pillaged.clear();
        pillaged.resize(districtCount, false);
        ReadIndexHashArrayVersioned(stream, pillaged.begin(), definitions,
                                    version, 3, false);

        auto& districts = value.EditPlayer().EditDistricts();
        for (GameCore::City::Districts::DistrictIDList::const_iterator it = value.m_kDistricts.begin();
             it != value.m_kDistricts.end(); ++it) {
            auto* district = districts.Find(*it);
            if (district)
                district->SetPillaged(pillaged[static_cast<std::size_t>(district->GetType())]);
        }
    }
    return stream;
}

} // namespace Serialization
