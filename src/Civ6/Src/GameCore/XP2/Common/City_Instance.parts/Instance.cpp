#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameCore_IndexTypes_Serializer.parts/Functions.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/City/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Instance = 51;

// Linux XP2 RVA 0x2890f30
OStream& operator<<(OStream& stream, const GameCore::City::Instance& value) {
    stream << CurrentVersion_City_Instance;
    stream << value.m_id;
    stream << value.m_kLocation;
    stream << value.m_eOwner;
    stream << value.m_eOriginalOwner;
    stream << value.m_eOwnerBeforeOccupation;
    stream << value.m_eLiberator;
    stream << value.m_cityAiId;
    stream << value.m_iPopulation;
    stream << value.m_bCapital;
    stream << value.m_bOriginalCapital;
    stream << value.m_eLastTransferType;
    stream << value.m_eJustConqueredFrom;
    stream << value.m_eJustRebelledFrom;
    stream << value.m_iLastBarbarianInvasionTurn;
    stream << value.m_bOccupied;
    stream << value.m_iLastWarmongerPenalty;
    stream << value.m_iProductionUnitChanges;
    stream << value.m_iProductionBuildingChanges;
    stream << value.m_iProductionDistrictChanges;
    stream << value.m_iWonderEnvoy;
    stream << value.m_bDelayedDeath;
    stream << value.m_bTransferring;
    stream << value.m_aYieldModifiers;
    stream << value.m_aFollowerYieldModifiers;
    stream << value.m_aYieldModifiersPerGovernorTitle;
    stream << value.m_aYieldChanges;
    stream << value.m_aYieldPerDistrict;
    stream << value.m_aExtraYieldPerPopulation;
    stream << value.m_aAllowIncomingRegionalStackingCounts;
    stream << value.m_aYieldPerUnitComplete;
    stream << value.m_aYieldPerBuildingComplete;
    stream << value.m_aYieldPerWonderComplete;
    stream << value.m_aYieldPerTerrainClassCities;
    stream << value.m_aProjectYield;
    stream << value.m_aYieldModifierFromFaithCity;
    stream << value.m_aCityHappinessModifierList;
    stream << value.m_aCityTerrainModifierList;
    stream << value.m_aCityImprovementValidTerrainList;
    stream << value.m_aCityYieldPerTerrainClassCitiesImprovementList;
    stream << value.m_uiProjectYieldProjectHash;
    stream << value.m_iHousingPerDistrict;
    stream << value.m_aDynamicBonuses;
    stream << value.m_aYieldPerTerrainType;
    stream << value.m_iMaxUnitLevel;
    stream << value.m_xUnitExperienceModifier;
    stream << value.m_iAttacksPerTurn;
    stream << value.m_iGreatPersonPointBonusPercent;
    stream << value.m_bSettlerConsumePop;
    stream << value.m_aYieldPerFlood;
    stream << value.m_iEspionageDefenseBonus;
    stream << value.m_bProjectProduction;
    stream << value.m_iPreventBypassOuterDefenses;
    stream << value.m_iPreventMeleeAttackOuterDefenses;
    stream << value.m_szName;
    stream << value.m_kAttributes;
    stream << value.m_kDistricts;
    stream << value.m_kCitizens;
    stream << value.m_kCulture;
    stream << value.m_kGold;
    stream << value.m_kGrowth;
    stream << value.m_kReligion;
    stream << value.m_kResources;
    stream << value.m_kBuildQueue;
    stream << value.m_kBuildings;
    stream << value.m_kCombat;
    stream << value.m_kTrade;
    stream << value.m_kCulturalIdentity;
    stream << value.m_kPower;
    value.m_kProperties.get().Serialize(
        stream, Data::VariantSerializationOptions::SaveKeyNames);
    stream << value.m_aiController;
    stream << value.m_iTurnCityFounded;
    stream << value.m_aAllowedImprovements;
    stream << value.m_aPopulationChangeOnCreation;
    stream << value.m_aYieldChangeBonusWithPowerModifier;
    return stream;
}

// Linux XP2 RVA 0x28913c0
IStream& operator>>(IStream& stream, GameCore::City::Instance& writeTo) {
    int iVersion;
    stream >> iVersion;
    stream >> writeTo.m_id;
    stream >> writeTo.m_kLocation;
    stream >> writeTo.m_eOwner;
    stream >> writeTo.m_eOriginalOwner;
    ReadVersioned(stream, writeTo.m_eOwnerBeforeOccupation, iVersion, 5,
                  writeTo.m_eOwner);
    ReadVersioned(stream, writeTo.m_eLiberator, iVersion, 31, GameCore::PlayerTypes(-1));
    stream >> writeTo.m_cityAiId;
    stream >> writeTo.m_iPopulation;
    stream >> writeTo.m_bCapital;
    ReadVersioned(stream, writeTo.m_bOriginalCapital, iVersion, 3, false);
    ReadVersioned(stream, writeTo.m_eLastTransferType, iVersion, 28,
                  static_cast<GameCore::CityTransferTypes>(0));

    if (iVersion >= 6) {
        stream >> writeTo.m_eJustConqueredFrom;
    } else if (iVersion >= 2) {
        bool bTemp;
        stream >> bTemp;
        writeTo.m_eJustConqueredFrom = GameCore::PlayerTypes(-1);
    }
    ReadVersioned(stream, writeTo.m_eJustRebelledFrom, iVersion, 29,
                  GameCore::PlayerTypes(-1));
    ReadVersioned(stream, writeTo.m_iLastBarbarianInvasionTurn, iVersion, 9, -1);
    ReadVersioned(stream, writeTo.m_bOccupied, iVersion, 4, false);

    if (iVersion >= 13 && iVersion <= 42) {
        int TempInt;
        stream >> TempInt;
        for (int& Penalty : writeTo.m_iLastWarmongerPenalty.edit())
            Penalty = TempInt;
    }
    ReadVersioned(stream, writeTo.m_iLastWarmongerPenalty.edit(), iVersion, 43,
                  writeTo.m_iLastWarmongerPenalty.get());
    ReadVersioned(stream, writeTo.m_iProductionUnitChanges, iVersion, 7, 0);
    ReadVersioned(stream, writeTo.m_iProductionBuildingChanges, iVersion, 7, 0);
    ReadVersioned(stream, writeTo.m_iProductionDistrictChanges, iVersion, 7, 0);
    ReadVersioned(stream, writeTo.m_iWonderEnvoy, iVersion, 14, 0);
    stream >> writeTo.m_bDelayedDeath;
    if (iVersion >= 12) stream >> writeTo.m_bTransferring;

    using YieldList = GameCore::IndexList<
        int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
        &GameCore::Definitions::GetYieldDefinitions, void>;
    using FixedPointYieldList = GameCore::IndexList<
        FixedPointT<8>,
        GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>,
        &GameCore::Definitions::GetYieldDefinitions, void>;

    if (iVersion >= 37 && iVersion <= 44) {
        FixedPointYieldList oldCachedCityYields;
        stream >> oldCachedCityYields;
    }
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aYieldModifiers.edit(), false);
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aFollowerYieldModifiers.edit(), false);
    if (iVersion >= 34) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldModifiersPerGovernorTitle.edit(), false);
    } else {
        writeTo.m_aYieldModifiersPerGovernorTitle.edit().Reset(FixedPointT<8>(0));
    }
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aYieldChanges.edit(), false);
    GameCore::IndexSerializer::YieldTypes_ReadArray(
        stream, writeTo.m_aYieldPerDistrict.edit(), false);

    if (iVersion >= 30) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aExtraYieldPerPopulation.edit(), false);
    } else if (iVersion >= 21) {
        YieldList tempYieldArray;
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, tempYieldArray, false);
        uint i = 0;
        for (int value : tempYieldArray) {
            writeTo.m_aExtraYieldPerPopulation.edit()[i] =
                FixedPointT<8>(value);
            ++i;
        }
    } else {
        writeTo.m_aExtraYieldPerPopulation.edit().Reset(FixedPointT<8>(0));
    }
    if (iVersion >= 26) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aAllowIncomingRegionalStackingCounts.edit(), false);
    } else {
        writeTo.m_aAllowIncomingRegionalStackingCounts.edit().Reset(0);
    }
    if (iVersion >= 16) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerUnitComplete.edit(), false);
    } else {
        writeTo.m_aYieldPerUnitComplete.edit().Reset(0);
    }
    if (iVersion >= 47) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerBuildingComplete.edit(), false);
    } else {
        writeTo.m_aYieldPerBuildingComplete.edit().Reset(0);
    }
    if (iVersion >= 47) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerWonderComplete.edit(), false);
    } else {
        writeTo.m_aYieldPerWonderComplete.edit().Reset(0);
    }
    if (iVersion >= 41) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerTerrainClassCities.edit(), false);
    } else {
        writeTo.m_aYieldPerTerrainClassCities.edit().Reset(0);
    }
    if (iVersion >= 10) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aProjectYield.edit(), false);
    } else {
        writeTo.m_aProjectYield.edit().Reset(FixedPointT<8>(0));
    }
    if (iVersion >= 49) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldModifierFromFaithCity.edit(), false);
    } else {
        writeTo.m_aYieldModifierFromFaithCity.edit().Reset(0);
    }

    ReadVersioned(stream, writeTo.m_aCityHappinessModifierList, iVersion, 19,
                  writeTo.m_aCityHappinessModifierList);
    ReadVersioned(stream, writeTo.m_aCityTerrainModifierList, iVersion, 40,
                  writeTo.m_aCityTerrainModifierList);
    ReadVersioned(stream, writeTo.m_aCityImprovementValidTerrainList, iVersion, 42,
                  writeTo.m_aCityImprovementValidTerrainList);
    ReadVersioned(stream, writeTo.m_aCityYieldPerTerrainClassCitiesImprovementList,
                  iVersion, 44, writeTo.m_aCityYieldPerTerrainClassCitiesImprovementList);
    ReadVersioned(stream, writeTo.m_uiProjectYieldProjectHash, iVersion, 11, 0xffffffffu);
    ReadVersioned(stream, writeTo.m_iHousingPerDistrict, iVersion, 20, 0);
    stream >> writeTo.m_aDynamicBonuses;
    ReadVersioned(stream, writeTo.m_aYieldPerTerrainType, iVersion, 50,
                  writeTo.m_aYieldPerTerrainType);
    stream >> writeTo.m_iMaxUnitLevel;
    stream >> writeTo.m_xUnitExperienceModifier;
    ReadVersioned(stream, writeTo.m_iAttacksPerTurn, iVersion, 18, 1);
    ReadVersioned(stream, writeTo.m_iGreatPersonPointBonusPercent, iVersion, 19, 0);
    ReadVersioned(stream, writeTo.m_bSettlerConsumePop, iVersion, 23, true);

    if (iVersion >= 38) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldPerFlood.edit(), false);
    } else {
        writeTo.m_aYieldPerFlood.edit().Reset(0);
    }
    ReadVersioned(stream, writeTo.m_iEspionageDefenseBonus, iVersion, 25, 0);
    ReadVersioned(stream, writeTo.m_bProjectProduction, iVersion, 32, false);
    ReadVersioned(stream, writeTo.m_iPreventBypassOuterDefenses, iVersion, 48, 0);
    ReadVersioned(stream, writeTo.m_iPreventMeleeAttackOuterDefenses, iVersion, 48, 0);

    if (iVersion >= 33 && iVersion <= 34) {
        GameCore::CityTransferTypes oldTransferType;
        stream >> oldTransferType;
    }
    stream >> writeTo.m_szName;
    stream >> writeTo.m_kAttributes;
    stream >> writeTo.m_kDistricts;
    stream >> writeTo.m_kCitizens;
    stream >> writeTo.m_kCulture;
    stream >> writeTo.m_kGold;
    stream >> writeTo.m_kGrowth;
    stream >> writeTo.m_kReligion;
    stream >> writeTo.m_kResources;
    stream >> writeTo.m_kBuildQueue;
    stream >> writeTo.m_kBuildings;
    stream >> writeTo.m_kCombat;
    stream >> writeTo.m_kTrade;
    if (iVersion >= 17) stream >> writeTo.m_kCulturalIdentity;
    if (iVersion >= 36) stream >> writeTo.m_kPower;
    writeTo.m_kProperties.edit().Unserialize(stream, nullptr);
    stream >> writeTo.m_aiController;
    ReadVersioned(stream, writeTo.m_iTurnCityFounded, iVersion, 8, 0);
    if (iVersion >= 24) stream >> writeTo.m_aAllowedImprovements;
    ReadVersioned(stream, writeTo.m_aPopulationChangeOnCreation, iVersion, 39,
                  writeTo.m_aPopulationChangeOnCreation);
    if (iVersion >= 46) {
        GameCore::IndexSerializer::YieldTypes_ReadArray(
            stream, writeTo.m_aYieldChangeBonusWithPowerModifier.edit(), false);
    } else {
        writeTo.m_aYieldChangeBonusWithPowerModifier.edit().Reset(0);
    }

    writeTo.m_syncArchive.SetID(writeTo.GetComponentID().GetBits());
    writeTo.ResetCache();
    return stream;
}

} // namespace Serialization
