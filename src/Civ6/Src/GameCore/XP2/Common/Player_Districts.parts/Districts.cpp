#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Player/Districts.cpp.h"

namespace Serialization {

static const int DistrictCreateYield_CurrentVersion = 1;
static const int DistrictCreateUnit_CurrentVersion = 1;
static const int DistrictAndBuildingsCreateUnitWithAbilityByClass_CurrentVersion = 1;
static const int DistrictUnlockTech_CurrentVersion = 1;
static const int DistrictUnlockCivic_CurrentVersion = 1;

// Linux XP2 RVA 0x2adfc90
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictCreateYield& value) {
    stream << DistrictCreateYield_CurrentVersion;
    stream << value.m_eDistrict;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_bYieldBasedOnAppeal;
    stream << value.m_bMustReplaceImprovement;
    stream << value.m_eImprovement;
    return stream;
}

// Linux XP2 RVA 0x2adfd00
IStream& operator>>(IStream& stream, GameCore::Player::DistrictCreateYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    stream >> value.m_bYieldBasedOnAppeal;
    stream >> value.m_bMustReplaceImprovement;
    stream >> value.m_eImprovement;
    return stream;
}

// Linux XP2 RVA 0x2adfd70
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictCreateUnit& value) {
    stream << DistrictCreateUnit_CurrentVersion;
    stream << value.m_eDistrict;
    stream << value.m_eUnitTypeHash;
    return stream;
}

// Linux XP2 RVA 0x2adfdb0
IStream& operator>>(IStream& stream, GameCore::Player::DistrictCreateUnit& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eUnitTypeHash;
    return stream;
}

// Linux XP2 RVA 0x2adfdf0
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass& value) {
    stream << DistrictAndBuildingsCreateUnitWithAbilityByClass_CurrentVersion;
    stream << value.m_eAbility;
    stream << value.m_eDistrict;
    stream << value.m_ePromotionClass;
    return stream;
}

// Linux XP2 RVA 0x2adfe40
IStream& operator>>(IStream& stream, GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass& value) {
    int version;
    stream >> version;
    stream >> value.m_eAbility;
    stream >> value.m_eDistrict;
    stream >> value.m_ePromotionClass;
    return stream;
}

// Linux XP2 RVA 0x2adfe90
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictUnlockTech& value) {
    stream << DistrictUnlockTech_CurrentVersion;
    stream << value.m_eDistrict;
    stream << value.m_eTechnology;
    return stream;
}

// Linux XP2 RVA 0x2adfed0
IStream& operator>>(IStream& stream, GameCore::Player::DistrictUnlockTech& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eTechnology;
    return stream;
}

// Linux XP2 RVA 0x2adff10
OStream& operator<<(OStream& stream, const GameCore::Player::DistrictUnlockCivic& value) {
    stream << DistrictUnlockCivic_CurrentVersion;
    stream << value.m_eDistrict;
    stream << value.m_eCivic;
    return stream;
}

// Linux XP2 RVA 0x2adff50
IStream& operator>>(IStream& stream, GameCore::Player::DistrictUnlockCivic& value) {
    int version;
    stream >> version;
    stream >> value.m_eDistrict;
    stream >> value.m_eCivic;
    return stream;
}

static const int PlayerDistricts_CurrentVersion = 8;

// Linux XP2 RVA 0x2adff90
OStream& operator<<(OStream& stream, const GameCore::Player::Districts& value) {
    stream << PlayerDistricts_CurrentVersion;
    stream << value.m_kDistricts;
    stream << value.m_iFreeBuildingWhenSpecialtyDistrictConstructed;
    stream << value.m_iEnvoysNonSpecialty;
    WriteIndexHashArray(stream, &value.m_aCurrentDistrictCost.get().front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.get().front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aSpecificDistrictGrantEnvoys.get().front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aDistrictCannotBeBuiltAdjacentToCity.get().front(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, &value.m_aFeatureRequiredForSpecialtyDistricts.get().front(),
                        GameCore::Definitions::GetFeatureDefinitions());
    stream << value.m_aCreationYields;
    stream << value.m_aCreationUnits;
    stream << value.m_aDistrictAndBuildingsCreationUnits;
    stream << value.m_aUnlockTechs;
    stream << value.m_aUnlockCivics;
    return stream;
}

// Linux XP2 RVA 0x2ae00e0
IStream& operator>>(IStream& stream, GameCore::Player::Districts& value) {
    int version;
    stream >> version;
    stream >> value.m_kDistricts;
    ReadVersioned(stream, value.m_iFreeBuildingWhenSpecialtyDistrictConstructed,
                  version, 6, 0);
    ReadVersioned(stream, value.m_iEnvoysNonSpecialty, version, 6, 0);

    if (version <= 1) {
        stream >> value.m_aCurrentDistrictCost;
        const auto& districtDefinitions = GameCore::Definitions::GetDistrictDefinitions();
        if (value.m_aCurrentDistrictCost.get().size() < districtDefinitions.GetCount()) {
            const auto previousCount = value.m_aCurrentDistrictCost.get().size();
            value.m_aCurrentDistrictCost.edit().resize(
                GameCore::Definitions::GetDistrictDefinitions().GetCount());
            for (unsigned i = previousCount; i < districtDefinitions.GetCount(); ++i) {
                value.m_aCurrentDistrictCost.edit()[i] = districtDefinitions.At(i)->GetCost();
            }
        }
    } else {
        ReadIndexHashArray(stream, &value.m_aCurrentDistrictCost.edit().front(),
                           GameCore::Definitions::GetDistrictDefinitions());
    }

    if (version >= 6) {
        ReadIndexHashArray(stream,
                           &value.m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.edit().front(),
                           GameCore::Definitions::GetDistrictDefinitions());
        ReadIndexHashArray(stream, &value.m_aSpecificDistrictGrantEnvoys.edit().front(),
                           GameCore::Definitions::GetDistrictDefinitions());
    }
    if (version >= 7) {
        ReadIndexHashArray(stream, &value.m_aDistrictCannotBeBuiltAdjacentToCity.edit().front(),
                           GameCore::Definitions::GetDistrictDefinitions());
    }
    if (version >= 8) {
        ReadIndexHashArray(stream, &value.m_aFeatureRequiredForSpecialtyDistricts.edit().front(),
                           GameCore::Definitions::GetFeatureDefinitions());
    }

    stream >> value.m_aCreationYields;
    if (version >= 3) stream >> value.m_aCreationUnits;
    if (version >= 5) stream >> value.m_aDistrictAndBuildingsCreationUnits;
    ReadVersioned(stream, value.m_aUnlockTechs.edit(), version, 4, value.m_aUnlockTechs.edit());
    ReadVersioned(stream, value.m_aUnlockCivics.edit(), version, 4, value.m_aUnlockCivics.edit());
    return stream;
}

} // namespace Serialization
