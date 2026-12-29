#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/City/Culture.cpp.h"

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace Serialization {

static const int CurrentVersion_City_Culture = 17;

// Linux XP2 RVA 0x287f7d0
OStream& operator<<(OStream& stream, const GameCore::City::TourismModifier& value) {
    stream << CurrentVersion_City_Culture;
    stream << value.m_eImprovement;
    stream << value.m_eGreatWorkObject;
    stream << value.m_bAffectsWonder;
    stream << value.m_bAffectsReligiousTourism;
    stream << value.m_iScalingFactor;
    stream << value.m_iTourismModifierID;
    return stream;
}

// Linux XP2 RVA 0x287f8f0
OStream& operator<<(OStream& stream, const GameCore::City::GreatWorkYieldModifier& value) {
    stream << CurrentVersion_City_Culture;
    stream << value.m_eGreatWorkObject;
    stream << value.m_eYield;
    stream << value.m_iYieldChange;
    stream << value.m_iScalingFactor;
    return stream;
}

// Linux XP2 RVA 0x287f950
IStream& operator>>(IStream& stream, GameCore::City::GreatWorkYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatWorkObject;
    if (version >= 8)
        stream >> value.m_eYield;
    else
        value.m_eYield = GameCore::YIELD_FOOD;
    ReadVersioned(stream, value.m_iYieldChange, version, 7, 0);
    stream >> value.m_iScalingFactor;
    return stream;
}

// Linux XP2 RVA 0x287fad0
IStream& operator>>(IStream& stream, GameCore::City::Culture& value) {
    int version;
    stream >> version;
    stream >> value.m_xCulture;
    stream >> value.m_iPlotsAcquired;
    stream >> value.m_iBorderExpansionModifier;
    if (version <= 2) {
        int legacyValue;
        ReadVersioned(stream, legacyValue, version, 2, 0);
        bool legacyFlag;
        ReadVersioned(stream, legacyFlag, version, 2, 0);
    }
    ReadVersioned(stream, value.m_eMinEraEnhancedTourism, version, 2,
                  static_cast<GameCore::EraTypes>(-1));
    ReadVersioned(stream, value.m_iEnhancedTourismModifier, version, 2, 0);
    ReadVersioned(stream, value.m_iImprovementTourismModifier, version, 15, 0);
    ReadVersioned(stream, value.m_iNationalParkTourismModifier, version, 15, 0);
    ReadVersioned(stream, value.m_iTourismFromGreenEnergyModifier, version, 17, 0);
    ReadVersioned(stream, value.m_aTourismModifiers, version, 3, value.m_aTourismModifiers);
    ReadVersioned(stream, value.m_aGreatWorkYieldModifiers, version, 5,
                  value.m_aGreatWorkYieldModifiers);
    ReadVersioned(stream, value.m_iExpendedGreatPersonTiles, version, 6, 0);
    ReadVersioned(stream, value.m_iPlotsAcquiredFromCulture, version, 9, 0);
    ReadVersioned(stream, value.m_iNextBuyablePlot, version, 10, -1);
    ReadVersioned(stream, value.m_iTourismPerFeature, version, 13, 0);
    ReadVersioned(stream, value.m_iLoyaltyFromGreatWorksCitizenModifier, version, 14, 0);
    ReadVersioned(stream, value.m_bNoCultureBorderExpansion, version, 16, 0);
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x287f9e0
OStream& operator<<(OStream& stream, const GameCore::City::Culture& value) {
    stream << CurrentVersion_City_Culture;
    stream << value.m_xCulture;
    stream << value.m_iPlotsAcquired;
    stream << value.m_iBorderExpansionModifier;
    stream << value.m_eMinEraEnhancedTourism;
    stream << value.m_iEnhancedTourismModifier;
    stream << value.m_iImprovementTourismModifier;
    stream << value.m_iNationalParkTourismModifier;
    stream << value.m_iTourismFromGreenEnergyModifier;
    stream << value.m_aTourismModifiers;
    stream << value.m_aGreatWorkYieldModifiers;
    stream << value.m_iExpendedGreatPersonTiles;
    stream << value.m_iPlotsAcquiredFromCulture;
    stream << value.m_iNextBuyablePlot;
    stream << value.m_iTourismPerFeature;
    stream << value.m_iLoyaltyFromGreatWorksCitizenModifier;
    stream << value.m_bNoCultureBorderExpansion;
    return stream;
}

} // namespace Serialization
