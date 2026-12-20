#include "GameCore/City/BuildingName.hpp"
#include "GameCore/City/Combat.hpp"
#include "GameCore/City/DistrictBuildingProductionModifier.hpp"
#include "GameCore/City/FeatureOverride.hpp"
#include "GameCore/City/FreePowerSource.hpp"
#include "GameCore/City/GeneratedPowerSource.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/GreatWorkYieldModifier.hpp"
#include "GameCore/City/HappinessModifiers.hpp"
#include "GameCore/City/ImprovementValidTerrain.hpp"
#include "GameCore/City/PlayerIdentityPresence.hpp"
#include "GameCore/City/ReligionInCity.hpp"
#include "GameCore/City/RequiredPowerSource.hpp"
#include "GameCore/City/TemporaryPowerSource.hpp"
#include "GameCore/City/TerrainClassYieldImprovementModifiers.hpp"
#include "GameCore/City/TerrainModifiers.hpp"
#include "GameCore/City/TourismModifier.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x284c120
OStream& operator<<(OStream& stream, const GameCore::City::FeatureOverride& value) {
    const int version = 16;
    stream << version;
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
    const int version = 16;
    stream << version;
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

// Linux XP2 RVA 0x2862690
OStream& operator<<(OStream& stream, const GameCore::City::GreatWorkSlot& value) {
    const int version = 10;
    stream << version;
    stream << value.m_eSlotType;
    stream << value.m_eGreatWorkIndex;
    return stream;
}

// Linux XP2 RVA 0x2862740
OStream& operator<<(OStream& stream, const GameCore::City::YieldChangeFromFeatures& value) {
    const int version = 10;
    stream << version;
    stream << value.m_eFeature;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2862790
IStream& operator>>(IStream& stream, GameCore::City::YieldChangeFromFeatures& value) {
    int version;
    stream >> version;
    stream >> value.m_eFeature;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x28627e0
OStream& operator<<(OStream& stream, const GameCore::City::BuildingName& value) {
    const int version = 10;
    stream << version;
    stream << value.m_eBuilding;
    stream << value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2862820
IStream& operator>>(IStream& stream, GameCore::City::BuildingName& value) {
    int version;
    stream >> version;
    stream >> value.m_eBuilding;
    stream >> value.m_sNameLocString;
    return stream;
}

// Linux XP2 RVA 0x2871980
OStream& operator<<(OStream& stream, const GameCore::City::Combat& value) {
    const int version = 7;
    stream << version;
    stream << value.m_iOuterDefenseStrengthModifier;
    stream << value.m_iInnerDefenseStrengthModifier;
    stream << value.m_iRangedStrikeStrengthModifier;
    stream << value.m_bSiegeProtection;
    stream << value.m_iAntiAirDefenseBonus;
    stream << value.m_iCityCombatBonus;
    stream << value.m_iCityFriendlyCombatBonus;
    stream << value.m_iAttackRangeModifier;
    stream << value.m_iHitPointsModifier;
    return stream;
}

// Linux XP2 RVA 0x2872120
OStream& operator<<(OStream& stream, const GameCore::City::PlayerIdentityPresence& value) {
    const int version = 14;
    stream << version;
    stream << value.ePlayer;
    stream << value.xIdentityTotal;
    stream << value.bRejectedCity;
    return stream;
}

// Linux XP2 RVA 0x287f7d0
OStream& operator<<(OStream& stream, const GameCore::City::TourismModifier& value) {
    const int version = 17;
    stream << version;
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
    const int version = 17;
    stream << version;
    stream << value.m_eGreatWorkObject;
    stream << value.m_eYield;
    stream << value.m_iYieldChange;
    stream << value.m_iScalingFactor;
    return stream;
}

// Linux XP2 RVA 0x2890d60
IStream& operator>>(IStream& stream, GameCore::City::HappinessModifiers& value) {
    stream >> value.m_eHappinessType;
    stream >> value.m_eGreatPersonClassType;
    stream >> value.m_eYieldType;
    stream >> value.iYieldAmount;
    stream >> value.iGreatPersonAmount;
    return stream;
}

// Linux XP2 RVA 0x2890db0
OStream& operator<<(OStream& stream, const GameCore::City::TerrainModifiers& value) {
    stream << value.m_eTerrainType;
    stream << value.m_eAdjacentImprovementType;
    stream << value.m_eYieldType;
    stream << value.iYieldAmount;
    return stream;
}

// Linux XP2 RVA 0x2890e00
IStream& operator>>(IStream& stream, GameCore::City::TerrainModifiers& value) {
    stream >> value.m_eTerrainType;
    stream >> value.m_eAdjacentImprovementType;
    stream >> value.m_eYieldType;
    stream >> value.iYieldAmount;
    return stream;
}

// Linux XP2 RVA 0x2890e50
OStream& operator<<(OStream& stream, const GameCore::City::ImprovementValidTerrain& value) {
    stream << value.m_eTerrainType;
    stream << value.m_eImprovementType;
    return stream;
}

// Linux XP2 RVA 0x2890e80
IStream& operator>>(IStream& stream, GameCore::City::ImprovementValidTerrain& value) {
    stream >> value.m_eTerrainType;
    stream >> value.m_eImprovementType;
    return stream;
}

// Linux XP2 RVA 0x2890eb0
OStream& operator<<(OStream& stream, const GameCore::City::TerrainClassYieldImprovementModifiers& value) {
    stream << value.m_eImprovementType;
    stream << value.m_eYieldType;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2890ef0
IStream& operator>>(IStream& stream, GameCore::City::TerrainClassYieldImprovementModifiers& value) {
    stream >> value.m_eImprovementType;
    stream >> value.m_eYieldType;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x28bdf70
OStream& operator<<(OStream& stream, const GameCore::City::FreePowerSource& value) {
    const int version = 10;
    stream << version;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_iNumUniqueSources;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28be070
OStream& operator<<(OStream& stream, const GameCore::City::TemporaryPowerSource& value) {
    const int version = 10;
    stream << version;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_kFromCity;
    return stream;
}

// Linux XP2 RVA 0x28be120
OStream& operator<<(OStream& stream, const GameCore::City::RequiredPowerSource& value) {
    const int version = 10;
    stream << version;
    stream << value.m_xAmount;
    stream << value.m_eBuildingSource;
    stream << value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be170
IStream& operator>>(IStream& stream, GameCore::City::RequiredPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eBuildingSource;
    stream >> value.m_eProjectSource;
    return stream;
}

// Linux XP2 RVA 0x28be1c0
OStream& operator<<(OStream& stream, const GameCore::City::GeneratedPowerSource& value) {
    const int version = 10;
    stream << version;
    stream << value.m_xAmount;
    stream << value.m_eSource;
    stream << value.m_xSourceConsumed;
    stream << value.m_kToCity;
    stream << value.m_kLocation;
    return stream;
}

// Linux XP2 RVA 0x28c2810
OStream& operator<<(OStream& stream, const GameCore::City::ReligionInCity& value) {
    const int version = 5;
    stream << version;
    stream << value.m_eReligion;
    stream << value.m_iFollowers;
    stream << value.m_xPressure;
    stream << value.m_bInitiationBonusPaid;
    return stream;
}

} // namespace Serialization
