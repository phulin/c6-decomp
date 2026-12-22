#include "GameCore/City/Culture.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/City/GreatWorkYieldModifier.hpp"
#include "GameCore/City/TourismModifier.hpp"
#include "Serialization/Array.inl"

namespace GameCore { extern YieldTypes YIELD_FOOD; }

namespace Serialization {

static const int CurrentVersion = 17;

// Linux XP2 RVA 0x287f7d0
OStream& operator<<(OStream& stream, const GameCore::City::TourismModifier& value) {
    stream << CurrentVersion;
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
    stream << CurrentVersion;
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

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x287f9e0
OStream& operator<<(OStream& stream, const GameCore::City::Culture& value) {
    stream << CurrentVersion;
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
