#include "GameCore/City/Growth.hpp"
#include "GameCore/City/FeatureAppealModifier.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "FixedPointT.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/City/Growth.cpp.h"

#include <climits>
#include <cstddef>

namespace Serialization {

static const int CurrentVersion_City_Growth = 23;

// Linux XP2 RVA 0x2889970
OStream& operator<<(OStream& stream, const GameCore::City::Growth& value) {
    const auto& features = GameCore::Definitions::GetFeatureDefinitions();

    stream << CurrentVersion_City_Growth;
    stream << value.m_xFood;
    stream << value.m_xOtherGrowthModifier;
    stream << value.m_iHousingFromWaterModifier;
    stream << value.m_iHousingFromBuildingsModifier;
    stream << value.m_iHousingFromImprovementsModifier;
    stream << value.m_iHousingFromDistrictsModifier;
    stream << value.m_iHousingFromCivicsModifier;
    stream << value.m_iAmenitiesFromEntertainmentModifier;
    stream << value.m_iAmenitiesFromCivicsModifier;
    stream << value.m_iExtraAppeal;
    stream << value.m_bUniversalFreshWaterHousingBonus;
    stream << value.m_iHousingFromGreatPeopleModifier;
    stream << value.m_iHousingFromStartingEraModifier;
    stream << value.m_iHousingFromGreatWorksModifier;
    stream << value.m_iAmenitiesFromGreatPeopleModifier;
    stream << value.m_iAmenitiesFromReligionModifier;
    stream << value.m_iAmenitiesFromNationalParksModifier;
    stream << value.m_iAmenitiesFromStartingEraModifier;
    stream << value.m_iAmenitiesFromImprovementsModifier;
    stream << value.m_iTurnLastNotifiedStarvation;
    stream << value.m_iTurnLastNotifiedFoodFocus;
    stream << value.m_iTurnLastNotifiedNeedHousing;
    stream << value.m_iTurnLastNotifiedNeedAmenities;
    stream << value.m_iAmenitiesFromCityStatesModifier;
    stream << value.m_iAmenitiesFromGovernorsModifier;
    stream << value.m_iAmenitiesFromDistrictsModifier;
    stream << value.m_iAmenitiesFromNaturalWondersModifier;
    stream << value.m_iAmenitiesFromTraitsModifier;
    stream << value.m_iNoFreshWaterHousing;
    stream << value.m_iAddAmenityPerAdjacentLuxury;
    stream << value.m_iAmenitiesFromReligionFollowers;
    stream << value.m_iAmenitiesFromReligionMinimumFollowers;

    const unsigned int count = value.m_aFeatureAppealModifiers.size();
    stream << count;
    for (std::size_t i = 0; i < count; ++i) {
        stream << features.At(static_cast<unsigned int>(
            value.m_aFeatureAppealModifiers[i].m_eFeature))->GetTypeHash();
        stream << value.m_aFeatureAppealModifiers[i].m_iModifier;
    }
    return stream;
}

// Linux XP2 RVA 0x2889bf0
IStream& operator>>(IStream& stream, GameCore::City::Growth& value) {
    const auto& features = GameCore::Definitions::GetFeatureDefinitions();

    int version;
    stream >> version;
    stream >> value.m_xFood;
    stream >> value.m_xOtherGrowthModifier;
    stream >> value.m_iHousingFromWaterModifier;
    stream >> value.m_iHousingFromBuildingsModifier;
    stream >> value.m_iHousingFromImprovementsModifier;
    stream >> value.m_iHousingFromDistrictsModifier;
    ReadVersioned(stream, value.m_iHousingFromCivicsModifier, version, 2, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromEntertainmentModifier, version, 8, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromCivicsModifier, version, 2, 0);
    ReadVersioned(stream, value.m_iExtraAppeal, version, 3, 0);
    ReadVersioned(stream, value.m_bUniversalFreshWaterHousingBonus, version, 4, 0);
    ReadVersioned(stream, value.m_iHousingFromGreatPeopleModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iHousingFromStartingEraModifier, version, 12, 0);
    ReadVersioned(stream, value.m_iHousingFromGreatWorksModifier, version, 23, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromGreatPeopleModifier, version, 5, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromReligionModifier, version, 6, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromNationalParksModifier, version, 10, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromStartingEraModifier, version, 12, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromImprovementsModifier, version, 15, 0);
    if (version >= 9 && version <= 16) {
        int unusedFollowers;
        int unusedMinimumFollowers;
        stream >> unusedFollowers;
        stream >> unusedMinimumFollowers;
    }
    ReadVersioned(stream, value.m_iTurnLastNotifiedStarvation, version, 11, INT_MIN);
    ReadVersioned(stream, value.m_iTurnLastNotifiedFoodFocus, version, 13, INT_MIN);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedHousing, version, 11, INT_MIN);
    ReadVersioned(stream, value.m_iTurnLastNotifiedNeedAmenities, version, 11, INT_MIN);
    ReadVersioned(stream, value.m_iAmenitiesFromCityStatesModifier, version, 14, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromGovernorsModifier, version, 16, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromDistrictsModifier, version, 18, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromNaturalWondersModifier, version, 19, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromTraitsModifier, version, 20, 0);
    ReadVersioned(stream, value.m_iNoFreshWaterHousing, version, 22, 0);
    ReadVersioned(stream, value.m_iAddAmenityPerAdjacentLuxury, version, 22, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromReligionFollowers, version, 21, 0);
    ReadVersioned(stream, value.m_iAmenitiesFromReligionMinimumFollowers, version, 21, 0);

    if (version >= 7) {
        unsigned int count;
        stream >> count;
        value.m_aFeatureAppealModifiers.clear();
        for (unsigned int i = 0; i < count; ++i) {
            unsigned int featureHash;
            stream >> featureHash;
            GameCore::City::FeatureAppealModifier modifier;
            modifier.m_eFeature = static_cast<GameCore::FeatureTypes>(
                HashToIndex(featureHash, features));
            stream >> modifier.m_iModifier;
            value.m_aFeatureAppealModifiers.push_back(modifier);
        }
    }
    return stream;
}

} // namespace Serialization
