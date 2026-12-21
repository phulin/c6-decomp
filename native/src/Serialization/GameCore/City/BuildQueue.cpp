#include "GameCore/City/DistrictBuildingProductionModifier.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 16;

// Linux XP2 RVA 0x284c120
OStream& operator<<(OStream& stream, const GameCore::City::FeatureOverride& value) {
    stream << CurrentVersion;
    stream << value.eDistrict;
    stream << value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x284c160
IStream& operator>>(IStream& stream, GameCore::City::FeatureOverride& value) {
    int version;
    stream >> version;
    stream >> value.eDistrict;
    stream >> value.eFeature;
    return stream;
}

// Linux XP2 RVA 0x284c1a0
OStream& operator<<(OStream& stream, const GameCore::City::DistrictBuildingProductionModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eDistrict;
    stream << value.m_iModifier;
    return stream;
}

// Linux XP2 RVA 0x284c1e0
IStream& operator>>(IStream& stream, GameCore::City::DistrictBuildingProductionModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_iModifier;
    return stream;
}

} // namespace Serialization
