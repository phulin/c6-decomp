#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/Religion.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Religion = 20;

// Linux XP2 RVA 0x2b5d020
OStream& operator<<(OStream& stream, const GameCore::Player::BeliefYield& value) {
    stream << CurrentVersion_Player_Religion;
    stream << value.m_eBeliefYield;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_iPerXItems;
    stream << value.m_eDistrict;
    return stream;
}

// Linux XP2 RVA 0x2b5d100
OStream& operator<<(OStream& stream, const GameCore::Player::ReligionBuildingYieldModifier& value) {
    stream << CurrentVersion_Player_Religion;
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
    stream << CurrentVersion_Player_Religion;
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

// Linux XP2 RVA 0x2b5d3d0
IStream& operator>>(IStream& stream, GameCore::Player::Religion& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_xFaithBalance;
    stream >> value.m_xFaithRateChange;
    stream >> value.m_ePantheonType;
    stream >> value.m_iNumBeliefsEarned;
    stream >> value.m_kHolyCityCoord;
    stream >> value.m_BeliefYields;
    ReadVersioned(stream, value.m_BuildingYieldModifiers, iVersion, 9,
                  value.m_BuildingYieldModifiers);
    ReadVersioned(stream, value.m_iReligionBuildingDiscount, iVersion, 9, 0);
    stream >> value.m_iSpreadDistance;
    ReadVersioned(stream, value.m_iCombatLoss, iVersion, 11, 0);
    stream >> value.m_bInquisition;
    ReadVersioned(stream, value.m_bGainsAllFollowerBeliefs.edit(), iVersion, 3, 0);
    ReadVersioned(stream, value.m_bFounderBeliefOfMajorityReligion.edit(), iVersion, 10, false);
    ReadVersioned(stream, value.m_iFaithPerPeacefulReligionFounder.edit(), iVersion, 7, 0);
    ReadVersioned(stream, value.m_iAddFaithHarvestModifier.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_iAddFaithChopModifier.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_iAddFaithBarbarianPlunderModifier.edit(), iVersion, 6, 0);
    ReadVersioned(stream, value.m_bAdoptsAllyFoundedReligions.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_bTreatAllyCapitalAsHolyCity.edit(), iVersion, 2, 0);
    ReadVersioned(stream, value.m_bTreatHolySitesAsHolyCity.edit(), iVersion, 13, 0);
    ReadVersioned(stream, value.m_iSpreadMultiplier.edit(), iVersion, 4, 0);
    ReadVersioned(stream, value.m_eSpreadEnhancingTech.edit(), iVersion, 4,
                  static_cast<GameCore::TechTypes>(-1));
    ReadVersioned(stream, value.m_iTechEnabledSpreadMultiplier.edit(), iVersion, 4, 0);
    ReadVersioned(stream, value.m_iNaturalWonderRelic.edit(), iVersion, 8, 0);
    ReadVersioned(stream, value.m_iFaithFromDispersal.edit(), iVersion, 12, 0);
    ReadVersioned(stream, value.m_iReligiousPressurePerGreatPersonActivated.edit(), iVersion, 18, 0);
    ReadVersioned(stream, value.m_aiEnableWallAttackWholeGameSameReligion.edit(), iVersion, 19, 0);

    const auto& rPromotionClassDefinitions =
        GameCore::Definitions::GetUnitPromotionClassDefinitions();
    value.m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().resize(
        rPromotionClassDefinitions.GetCount());
    ReadIndexHashArrayVersioned(
        stream,
        &value.m_aiEnableWallAttackWholeGameSameReligionPromotionClass.edit().front(),
        rPromotionClassDefinitions, iVersion, 20, 0);

    ReadVersioned(stream, value.m_iStartInquisitionCharges.edit(), iVersion, 15, -1);
    ReadVersioned(stream, value.m_iSpreadTradeRoutePressureDestinationModifier.edit(),
                  iVersion, 17, 0);
    ReadVersioned(stream, value.m_iSpreadTradeRoutePressureOriginModifier.edit(),
                  iVersion, 17, 0);
    ReadVersioned(stream, value.m_eGreatPersonFounder.edit(), iVersion, 14,
                  static_cast<GameCore::GreatPersonIndividualTypes>(-1));
    ReadVersioned(stream, value.m_aUnitsReligionStrengthByReligion.edit(), iVersion, 16,
                  value.m_aUnitsReligionStrengthByReligion.get());
    return stream;
}

} // namespace Serialization
