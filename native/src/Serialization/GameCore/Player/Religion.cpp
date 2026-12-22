#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Religion.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Player/BeliefYield.hpp"
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 20;

// Linux XP2 RVA 0x2b5d020
OStream& operator<<(OStream& stream, const GameCore::Player::BeliefYield& value) {
    stream << CurrentVersion;
    stream << value.m_eBeliefYield;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_iPerXItems;
    stream << value.m_eDistrict;
    return stream;
}

// Linux XP2 RVA 0x2b5d100
OStream& operator<<(OStream& stream, const GameCore::Player::ReligionBuildingYieldModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eYield;
    stream << value.m_iMultiplier;
    stream << value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b5d150
IStream& operator>>(IStream& stream, GameCore::Player::ReligionBuildingYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iMultiplier;
    stream >> value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b5d1a0
OStream& operator<<(OStream& stream, const GameCore::Player::Religion& value) {
    stream << CurrentVersion;
    stream << value.m_xFaithBalance;
    stream << value.m_xFaithRateChange;
    stream << value.m_ePantheonType;
    stream << value.m_iNumBeliefsEarned;
    stream << value.m_kHolyCityCoord;
    stream << value.m_BeliefYields;
    stream << value.m_BuildingYieldModifiers;
    stream << value.m_iReligionBuildingDiscount;
    stream << value.m_iSpreadDistance;
    stream << value.m_iCombatLoss;
    stream << value.m_bInquisition;
    stream << value.m_bGainsAllFollowerBeliefs;
    stream << value.m_bFounderBeliefOfMajorityReligion;
    stream << value.m_iFaithPerPeacefulReligionFounder;
    stream << value.m_iAddFaithHarvestModifier;
    stream << value.m_iAddFaithChopModifier;
    stream << value.m_iAddFaithBarbarianPlunderModifier;
    stream << value.m_bAdoptsAllyFoundedReligions;
    stream << value.m_bTreatAllyCapitalAsHolyCity;
    stream << value.m_bTreatHolySitesAsHolyCity;
    stream << value.m_iSpreadMultiplier;
    stream << value.m_eSpreadEnhancingTech;
    stream << value.m_iTechEnabledSpreadMultiplier;
    stream << value.m_iNaturalWonderRelic;
    stream << value.m_iFaithFromDispersal;
    stream << value.m_iReligiousPressurePerGreatPersonActivated;
    stream << value.m_aiEnableWallAttackWholeGameSameReligion;
    WriteIndexHashArray(stream, &value.m_aiEnableWallAttackWholeGameSameReligionPromotionClass.get().front(),
                        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    stream << value.m_iStartInquisitionCharges;
    stream << value.m_iSpreadTradeRoutePressureDestinationModifier;
    stream << value.m_iSpreadTradeRoutePressureOriginModifier;
    stream << value.m_eGreatPersonFounder;
    stream << value.m_aUnitsReligionStrengthByReligion;
    return stream;
}

} // namespace Serialization
