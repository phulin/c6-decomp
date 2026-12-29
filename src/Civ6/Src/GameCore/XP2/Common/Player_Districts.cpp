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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "au/GameCore/Player/Districts.cpp.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "au/GameCore/Player/DistrictCreateYield.cpp.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Player/DistrictCreateUnit.cpp.h"
#include "au/GameCore/Player/DistrictAndBuildingsCreateUnitWithAbilityByClass.cpp.h"
#include "au/GameCore/Player/DistrictUnlockTech.cpp.h"
#include "au/GameCore/Player/DistrictUnlockCivic.cpp.h"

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

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae4310
const GameCore::Player::Instance & Districts::GetPlayer() const {
    return *m_pPlayer;
}

// Linux XP2 RVA 0x2ae43e0
GameCore::Player::Instance & Districts::EditPlayer() {
    return *m_pPlayer;
}

} // namespace GameCore::Player

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include <algorithm>
#include <climits>

namespace GameCore { extern YieldTypes YIELD_GOLD, YIELD_FAITH, YIELD_SCIENCE, YIELD_CULTURE; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2ae08f0
Districts::~Districts() { Uninitialize(); }

// Linux XP2 RVA 0x2ae1800
void Districts::AddDistrictCreateYield(GameCore::YieldTypes yield, GameCore::DistrictTypes district, int amount, bool per_appeal, bool require_improvement, GameCore::ImprovementTypes improvement) {
    m_aCreationYields.get().begin();
    m_aCreationYields.get().end();
    DistrictCreateYield row;
    row.m_eYield = yield;
    row.m_eDistrict = district;
    row.m_iAmount = amount;
    row.m_bYieldBasedOnAppeal = per_appeal;
    row.m_bMustReplaceImprovement = require_improvement;
    row.m_eImprovement = improvement;
    m_aCreationYields.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae1eb0
void Districts::AddDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::UnitAbilityTypes ability, GameCore::DistrictTypes type, GameCore::UnitPromotionClassTypes promotion_class) {
    DistrictAndBuildingsCreateUnitWithAbilityByClass row;
    row.m_eAbility = ability;
    row.m_eDistrict = type;
    row.m_ePromotionClass = promotion_class;
    m_aDistrictAndBuildingsCreationUnits.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae2300
void Districts::SetDistrictUnlockCivic(GameCore::DistrictTypes district, GameCore::CivicTypes civic) {
    DistrictUnlockCivic row;
    row.m_eDistrict = district;
    row.m_eCivic = civic;
    m_aUnlockCivics.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae2410
void Districts::SetDistrictUnlockTech(GameCore::DistrictTypes district, GameCore::TechTypes tech) {
    DistrictUnlockTech row;
    row.m_eDistrict = district;
    row.m_eTechnology = tech;
    m_aUnlockTechs.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae12a0
GameCore::District::Instance * Districts::CreateAt(GameCore::IDType listID) {
    return m_kDistricts.AddAt(listID);
}

// Linux XP2 RVA 0x2ae12e0
GameCore::District::Instance * Districts::Find(GameCore::IDType id) const {
    return m_kDistricts.Find(id);
}

// Linux XP2 RVA 0x2ae12f0
int Districts::GetCost(GameCore::DistrictTypes eDistrict) const {
    return m_aCurrentDistrictCost.get()[static_cast<size_t>(eDistrict)];
}

// Linux XP2 RVA 0x2ae4830
bool Districts::GetFreeBuildingWhenSpecialtyDistrictConstructed() {
    return m_iFreeBuildingWhenSpecialtyDistrictConstructed.get() > 0;
}

// Linux XP2 RVA 0x2ae4840
int Districts::GetEnvoysNonSpecialty() {
    return m_iEnvoysNonSpecialty.get();
}

// Linux XP2 RVA 0x2c8f590
RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Districts::Begin() {
    return m_kDistricts.Begin();
}

// Linux XP2 RVA 0x2c8f5d0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::iterator Districts::End() {
    return m_kDistricts.End();
}

// Linux XP2 RVA 0x2ae1280
GameCore::District::Instance * Districts::Create(GameCore::PlotCoord kLocation, GameCore::DistrictTypes eDistrictType, GameCore::City::Instance * pkOwner) {
    return Create(kLocation.x, kLocation.y, eDistrictType, pkOwner);
}

// Linux XP2 RVA 0x2ae20b0
bool Districts::GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(GameCore::DistrictTypes eDistrict) {
    return eDistrict != DistrictTypes::NO_DISTRICT && m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.get()[static_cast<size_t>(eDistrict)] > 0;
}

// Linux XP2 RVA 0x2ae20e0
int Districts::GetSpecificDistrictGrantEnvoys(GameCore::DistrictTypes eDistrict) {
    return eDistrict == DistrictTypes::NO_DISTRICT ? 0 : m_aSpecificDistrictGrantEnvoys.get()[static_cast<size_t>(eDistrict)];
}

// Linux XP2 RVA 0x2ae2100
bool Districts::GetDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) const {
    if (eDistrict != DistrictTypes::NO_DISTRICT) return m_aDistrictCannotBeBuiltAdjacentToCity.get()[static_cast<size_t>(eDistrict)] > 0;
    return false;
}

// Linux XP2 RVA 0x2ae1cd0
void Districts::AddDistrictCreateUnit(GameCore::DistrictTypes eDistrict, GameCore::UnitTypes eUnit) {
    const auto& units = Definitions::GetUnitDefinitions();
    m_aCreationUnits.get().begin();
    m_aCreationUnits.get().end();
    DistrictCreateUnit row;
    row.m_eDistrict = eDistrict;
    row.m_eUnitTypeHash = units.At(static_cast<uint>(eUnit))->GetUnitTypeHash();
    m_aCreationUnits.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae2130
bool Districts::HasAnyRequiredFeatures() const {
    for (const auto* feature : Definitions::GetFeatureDefinitions()) {
        if (m_aFeatureRequiredForSpecialtyDistricts.get()[feature->GetCollectionIndex()] > 0)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ae2240
bool Districts::HasDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const {
    for (const auto& row : m_aUnlockCivics.get()) {
        if (row.m_eDistrict == eDistrict && GetPlayer().GetCulture().HasCivic(row.m_eCivic))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ae2350
bool Districts::HasDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const {
    for (const auto& row : m_aUnlockTechs.get()) {
        if (row.m_eDistrict == eDistrict && GetPlayer().GetTechs().HasTech(row.m_eTechnology))
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2ae1960
int Districts::GetDistrictCreationYield(YieldTypes& yield, DistrictTypes district,
                                         const Map::Plot::Instance* plot) const {
    const auto improvement = plot->GetImprovementType();
    yield = YieldTypes::NO_YIELD;
    for (auto it = m_aCreationYields.get().begin(); it != m_aCreationYields.get().end(); ++it) {
        if (district != it->m_eDistrict ||
            (it->m_bMustReplaceImprovement && improvement != it->m_eImprovement)) continue;
        int scale = 1;
        if (it->m_bYieldBasedOnAppeal) scale = plot->GetAppeal();
        if (scale <= 0) continue;
        const int amount = static_cast<int>(static_cast<unsigned>(scale) * it->m_iAmount);
        if (amount <= 0) continue;
        yield = it->m_eYield;
        return amount;
    }
    return 0;
}

// Linux XP2 RVA 0x2ae03e0
Districts::Districts(GameCore::Player::Instance* pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerDistricts"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_kDistricts(),
      m_iFreeBuildingWhenSpecialtyDistrictConstructed(
          AutoVariableString("m_iFreeBuildingWhenSpecialtyDistrictConstructed"), m_syncArchive),
      m_iEnvoysNonSpecialty(AutoVariableString("m_iEnvoysNonSpecialty"), m_syncArchive),
      m_aCurrentDistrictCost(AutoVariableString("m_aCurrentDistrictCost"), m_syncArchive),
      m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept(
          AutoVariableString("m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept"), m_syncArchive),
      m_aSpecificDistrictGrantEnvoys(AutoVariableString("m_aSpecificDistrictGrantEnvoys"), m_syncArchive),
      m_aDistrictCannotBeBuiltAdjacentToCity(
          AutoVariableString("m_aDistrictCannotBeBuiltAdjacentToCity"), m_syncArchive),
      m_aFeatureRequiredForSpecialtyDistricts(
          AutoVariableString("m_aFeatureRequiredForSpecialtyDistricts"), m_syncArchive),
      m_districtBuildMap(AutoVariableString("m_districtBuildMap"), m_syncArchive),
      m_aCreationYields(AutoVariableString("m_aCreationYields"), m_syncArchive),
      m_aCreationUnits(AutoVariableString("m_aCreationUnits"), m_syncArchive),
      m_aDistrictAndBuildingsCreationUnits(
          AutoVariableString("m_aDistrictAndBuildingsCreationUnits"), m_syncArchive),
      m_aUnlockTechs(AutoVariableString("m_aUnlockTechs"), m_syncArchive),
      m_aUnlockCivics(AutoVariableString("m_aUnlockCivics"), m_syncArchive) {}

// Linux XP2 RVA 0x2ae0a90
void Districts::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
    m_kDistricts.Clear();
    m_aCurrentDistrictCost.edit().clear();
    m_aCreationYields.edit().clear();
    m_aCreationUnits.edit().clear();
    m_aDistrictAndBuildingsCreationUnits.edit().clear();
    m_aUnlockTechs.edit().clear();
    m_aUnlockCivics.edit().clear();
}

// Linux XP2 RVA 0x2ae0b30
void Districts::Reset() {
    m_kDistricts.Clear();
    m_iFreeBuildingWhenSpecialtyDistrictConstructed = 0;
    m_iEnvoysNonSpecialty = 0;
    m_aCreationYields.edit().clear();
    m_aCreationUnits.edit().clear();
    m_aDistrictAndBuildingsCreationUnits.edit().clear();
    SetCanEverZone();

    const auto& districts = Definitions::GetDistrictDefinitions();
    const auto& features = Definitions::GetFeatureDefinitions();
    m_aCurrentDistrictCost.edit().clear();
    m_aCurrentDistrictCost.edit().resize(districts.GetCount(), 0);
    m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.edit().clear();
    m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.edit().resize(districts.GetCount(), 0);
    m_aSpecificDistrictGrantEnvoys.edit().clear();
    m_aSpecificDistrictGrantEnvoys.edit().resize(districts.GetCount(), 0);
    m_aDistrictCannotBeBuiltAdjacentToCity.edit().clear();
    m_aDistrictCannotBeBuiltAdjacentToCity.edit().resize(districts.GetCount(), 0);
    m_aFeatureRequiredForSpecialtyDistricts.edit().clear();
    m_aFeatureRequiredForSpecialtyDistricts.edit().resize(features.GetCount(), 0);

    auto districtIt = districts.begin();
    const auto districtEnd = districts.end();
    for (; districtIt != districtEnd; ++districtIt) {
        const int index = (*districtIt)->GetCollectionIndex();
        const int cost = (*districtIt)->GetCost();
        m_aCurrentDistrictCost.edit()[index] = cost;
    }
    m_aUnlockTechs.edit().clear();
    m_aUnlockCivics.edit().clear();
}

// Linux XP2 RVA 0x2ae1160
void Districts::Initialize(GameCore::Player::Instance* pPlayer) {
    if (pPlayer->IsParticipant()) {
        const GameCore::Player::ComponentID id(pPlayer->GetID(), 0, GameCore::Player::ComponentID::PLAYER_DISTRICTS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
    Reset();
}

// Linux XP2 RVA 0x2ae11c0
GameCore::District::Instance* Districts::Create(int iX, int iY,
    GameCore::DistrictTypes eDistrictType, GameCore::City::Instance* pkOwner) {
    GameCore::District::Instance* district = nullptr;
    GameCore::IDType id = m_kDistricts.Add(&district);
    if (district) {
        district->m_id = id;
        district->SetLocation(iX, iY);
        district->SetCity(pkOwner);
        district->SetType(eDistrictType);
        district->GetCombat().Restore();
        district->m_syncArchive.SetID(district->GetComponentID().GetBits());
    }
    return district;
}

// Linux XP2 RVA 0x2ae12b0
void Districts::Destroy(GameCore::District::Instance* pkDistrict) {
    if (pkDistrict) {
        const auto id = pkDistrict->GetID();
        m_kDistricts.Remove(id);
    }
}

// Linux XP2 RVA 0x2ae17a0
void Districts::RecomputeAllCosts() {
    const auto& districts = Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    while (it != end) {
        RecomputeCost(GameCore::DistrictTypes((*it)->GetCollectionIndex()));
        ++it;
    }
}

// Linux XP2 RVA 0x2ae18a0
void Districts::RemoveDistrictCreateYield(GameCore::YieldTypes eYield, GameCore::DistrictTypes eDistrict) {
    // Linux XP2 RVA 0x2ae2fb0
    const auto matches = [&eYield, &eDistrict](const DistrictCreateYield& row) {
        return row.m_eYield == eYield && row.m_eDistrict == eDistrict;
    };
    auto it = std::find_if(m_aCreationYields.edit().begin(), m_aCreationYields.edit().end(), matches);
    if (it != m_aCreationYields.get().end()) m_aCreationYields.edit().erase(it);
}

// Linux XP2 RVA 0x2ae1d60
void Districts::RemoveDistrictCreateUnit(GameCore::DistrictTypes eDistrict) {
    // Linux XP2 RVA 0x2ae2fd0
    const auto matches = [&eDistrict](const DistrictCreateUnit& row) {
        return row.m_eDistrict == eDistrict;
    };
    auto it = std::find_if(m_aCreationUnits.edit().begin(), m_aCreationUnits.edit().end(), matches);
    if (it != m_aCreationUnits.get().end()) m_aCreationUnits.edit().erase(it);
}

// Linux XP2 RVA 0x2ae1e10
GameCore::UnitTypes Districts::GetDistrictCreationUnit(GameCore::DistrictTypes eDistrict) const {
    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x2ae2fe0
    const auto matches = [&eDistrict](const DistrictCreateUnit& row) {
        return row.m_eDistrict == eDistrict;
    };
    const auto it = std::find_if(m_aCreationUnits.get().begin(), m_aCreationUnits.get().end(), matches);
    if (it != m_aCreationUnits.get().end()) return GameCore::UnitTypes(units.Find(it->m_eUnitTypeHash)->GetCollectionIndex());
    return GameCore::UnitTypes(-1);
}

// Linux XP2 RVA 0x2ae1f90
void Districts::CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(
    GameCore::DistrictTypes eDistrict, GameCore::City::Instance* pCity) {
    if (eDistrict == GameCore::DistrictTypes(-1) || !pCity) return;
    const auto& entries = m_aDistrictAndBuildingsCreationUnits.get();
    // Linux XP2 RVA 0x2ae2ff0
    const auto matches = [&eDistrict](const DistrictAndBuildingsCreateUnitWithAbilityByClass& row) {
        return row.m_eDistrict == eDistrict;
    };
    const auto it = std::find_if(entries.begin(), entries.end(), matches);
    if (it == entries.end()) return;

    const auto unit = GetPlayer().GetStats().GetBestUnitOfPromotionClass(it->m_ePromotionClass);
    if (unit == GameCore::UnitTypes(-1)) return;
    Definitions::GetUnitDefinitions().Find(static_cast<unsigned>(unit));
    const auto* district = pCity->GetDistricts().GetDistrict(eDistrict, false);
    if (!district) return;
    auto* created = GameCore::City::Manager::CreateUnit(pCity, unit, district->GetLocation(),
        GameCore::MilitaryFormationTypes(0), true);
    if (created && it->m_eAbility != GameCore::UnitAbilityTypes(-1))
        created->AddAbilityCount(it->m_eAbility);
}

// Linux XP2 RVA 0x2ae1f10
void Districts::RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
    GameCore::UnitAbilityTypes eAbility, GameCore::DistrictTypes eDistrict,
    GameCore::UnitPromotionClassTypes ePromotionClass) {
    auto it = m_aDistrictAndBuildingsCreationUnits.edit().begin();
    while (it != m_aDistrictAndBuildingsCreationUnits.edit().end()) {
        if (it->m_eAbility == eAbility && it->m_eDistrict == eDistrict &&
            it->m_ePromotionClass == ePromotionClass) {
            m_aDistrictAndBuildingsCreationUnits.edit().erase(it);
            return;
        }
        ++it;
    }
}

// Linux XP2 RVA 0x2ae22b0
GameCore::CivicTypes Districts::FindDistrictUnlockModifiedCivic(GameCore::DistrictTypes eDistrict) const {
    const auto& entries = m_aUnlockCivics.get();
    auto it = entries.begin();
    const auto end = entries.end();
    for (; it != end; ++it)
        if (it->m_eDistrict == eDistrict) return it->m_eCivic;
    return GameCore::CivicTypes(-1);
}

// Linux XP2 RVA 0x2ae23c0
GameCore::TechTypes Districts::FindDistrictUnlockModifiedTech(GameCore::DistrictTypes eDistrict) const {
    const auto& entries = m_aUnlockTechs.get();
    auto it = entries.begin();
    const auto end = entries.end();
    for (; it != end; ++it)
        if (it->m_eDistrict == eDistrict) return it->m_eTechnology;
    return GameCore::TechTypes(-1);
}

// Linux XP2 RVA 0x2ae2460
GameCore::IDType Districts::FindCityConstructing(GameCore::DistrictTypes eDistrict) {
    for (auto it = m_kDistricts.Begin(); it != m_kDistricts.End(); it++) {
        if (it->GetType() == eDistrict) {
            if (!it->IsComplete()) return it->GetCityID();
        }
    }
    return 0xffffffffu;
}

// Linux XP2 RVA 0x2ae2530
int Districts::GetNumDistrictsOfType(GameCore::DistrictTypes eDistrict,
    bool includePillaged, bool includeIncomplete) const {
    int count = 0;
    auto it = m_kDistricts.Begin();
    while (it != m_kDistricts.End()) {
        if (it->GetType() == eDistrict) {
            if (includeIncomplete || it->IsComplete()) {
                if (includePillaged || !it->IsPillaged()) ++count;
            }
        }
        it++;
    }
    return count;
}

// Linux XP2 RVA 0x2ae2620
bool Districts::CanEverZone(GameCore::DistrictTypes eDistrict) const {
    const int index = static_cast<int>(GameCore::Types::GetIndex(eDistrict));
    return index >= 0 ? m_districtBuildMap.get()[index] == static_cast<GameCore::DistrictTypes>(index) : false;
}

// Linux XP2 RVA 0x2ae2660
GameCore::DistrictTypes Districts::GetBuildDistrict(GameCore::DistrictTypes eDistrict) const {
    const int index = static_cast<int>(GameCore::Types::GetIndex(eDistrict));
    if (index >= 0) return m_districtBuildMap.get()[index];
    return GameCore::DistrictTypes(-1);
}

// Linux XP2 RVA 0x2ae2690
bool Districts::HaveTechToZone(GameCore::DistrictTypes eDistrict, GameCore::TechTypes* pMissingTech) const {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    if (district) {
        const auto* prereq = district->GetPrereqTechReference();
        if (prereq) {
            const auto needed = static_cast<GameCore::TechTypes>(prereq->GetCollectionIndex());
            if (!GetPlayer().GetTechs().HasTech(needed) && !HasDistrictUnlockModifiedTech(eDistrict)) {
                if (pMissingTech) *pMissingTech = needed;
                return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2ae2720
bool Districts::HaveCivicToZone(GameCore::DistrictTypes eDistrict, GameCore::CivicTypes* pMissingCivic) const {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    if (district) {
        const auto* prereq = district->GetPrereqCivicReference();
        if (prereq) {
            const auto needed = static_cast<GameCore::CivicTypes>(prereq->GetCollectionIndex());
            if (!GetPlayer().GetCulture().HasCivic(needed) && !HasDistrictUnlockModifiedCivic(eDistrict)) {
                if (pMissingCivic) *pMissingCivic = needed;
                return false;
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2ae1310
int Districts::RecomputeCost(GameCore::DistrictTypes eDistrict) {
    const auto* district = Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    const auto model = GameCore::Definition::Utility::NameToCostProgressionModel(
        district->GetCostProgressionModelHash());
    int iBaseCost = district->GetCost();
    int iParam1 = district->GetCostProgressionParam1();
    int iUpdatedCost = iBaseCost;
    switch (model) {
    case GameCore::CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES:
    case GameCore::CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH: {
        int iData1 = GetPlayer().GetStats().GetNumDistrictsOfType(eDistrict, true, true, true);
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            model, iBaseCost, iParam1, iData1, m_pPlayer.edit());
        break;
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS: {
        const int iTechProgress = GetPlayer().GetTechs().GetPercentCompleteAllTechs();
        const int iCivicProgress = GetPlayer().GetCulture().GetPercentCompleteAllCivics();
        int iData1 = iTechProgress > iCivicProgress
            ? GetPlayer().GetTechs().GetPercentCompleteAllTechs()
            : GetPlayer().GetCulture().GetPercentCompleteAllCivics();
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            model, iBaseCost, iParam1, iData1, m_pPlayer.edit());
        break;
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_CITIES_PLUS_TECH: {
        int iData1 = GetPlayer().GetCities().GetCount();
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            model, iBaseCost, iParam1, iData1, m_pPlayer.edit());
        break;
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_OVER_AVG_PLUS_TECH: {
        const auto& stats = GetPlayer().GetStats();
        const int iCount = stats.GetNumDistrictsOfType(eDistrict, true, true, true);
        const auto xAverage = stats.GetAverageNumConstructableDistricts();
        int iData1;
        if (static_cast<float>(iCount) <= xAverage.AsFloat()) {
            iData1 = 0;
        } else {
            iData1 = static_cast<int>(static_cast<float>(iCount * 100) - xAverage.AsFloat() * 100.0f);
        }
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            model, iBaseCost, iParam1, iData1, m_pPlayer.edit());
        break;
    }
    case GameCore::CostProgressionModels::COST_PROGRESSION_NUM_UNDER_AVG_PLUS_TECH: {
        const auto& stats = GetPlayer().GetStats();
        const int iCount = stats.GetNumDistrictsOfType(eDistrict, true, true, true);
        const auto xAverage = stats.GetAverageNumConstructableDistricts();
        int iData1;
        if (xAverage.AsInt() > 0 && static_cast<float>(iCount) <= xAverage.AsFloat()) {
            iData1 = static_cast<int>(xAverage.AsFloat() * 100.0f -
                                      static_cast<float>(iCount) * 100.0f);
        } else {
            iData1 = 0;
        }
        iUpdatedCost = Rules::Economic::Get().ComputeCostEscalation(
            model, iBaseCost, iParam1, iData1, m_pPlayer.edit());
        break;
    }
    default:
        break;
    }

    FixedPoint xDistrictProductionEraMultiplier(1);
    if (GetPlayer().GetEra() != GameCore::EraTypes::NO_ERA) {
        const auto* const pconfig = Context::Globals::GetConfiguration();
        FixedPoint xDistrictProductionRate(GameCore::Player::Initializer::GetDistrictProductionRate(*pconfig));
        xDistrictProductionEraMultiplier =
            (FixedPoint(100) - xDistrictProductionRate) / FixedPoint(100);
    }
    iUpdatedCost = Rules::Economic::Get().AdjustForGameSpeed(iUpdatedCost);
    const int iCost = std::max((FixedPoint(iUpdatedCost) * xDistrictProductionEraMultiplier).AsInt(), 1);
    m_aCurrentDistrictCost.edit()[static_cast<size_t>(eDistrict)] = iCost;
    return iCost;
}

// Linux XP2 RVA 0x2ae1a10
void Districts::AwardDistrictCreateYield(GameCore::DistrictTypes eDistrict,
    GameCore::ImprovementTypes eOldImprovement, GameCore::Map::Plot::Instance* pkPlot) {
    for (auto it = m_aCreationYields.get().begin(); it != m_aCreationYields.get().end(); ++it) {
        if (it->m_eDistrict == eDistrict) {
            if (!it->m_bMustReplaceImprovement || eOldImprovement == it->m_eImprovement) {
                int iMultiplier = 1;
                if (it->m_bYieldBasedOnAppeal) iMultiplier = pkPlot->GetAppeal();

                int iAmount = it->m_iAmount;
                if (iMultiplier > 0) {
                    iAmount *= iMultiplier;
                } else {
                    iAmount = 0;
                }

                if (iAmount > 0) {
                    EditPlayer().GrantYield(it->m_eYield, FixedPoint(iAmount));
                    if (Context::Globals::ObserverCanSeePlayer(GetPlayer().GetID())) {
                        Localization::String text;
                        if (it->m_eYield == GameCore::YIELD_GOLD) {
                            {
                                const Localization::String label =
                                    Localization::Lookup("LOC_GOODYHUT_LARGE_GOLD_DESCRIPTION");
                                text = label;
                            }
                            text << iAmount;
                        } else if (it->m_eYield == GameCore::YIELD_FAITH) {
                            {
                                const Localization::String label =
                                    Localization::Lookup("LOC_GOOYDHUT_LARGE_FAITH_DESCRIPTION");
                                text = label;
                            }
                            text << iAmount;
                        } else if (it->m_eYield == GameCore::YIELD_SCIENCE) {
                            {
                                const Localization::String label =
                                    Localization::Lookup("LOC_GOODYHUT_LARGE_SCIENCE_DESCRIPTION");
                                text = label;
                            }
                            text << iAmount;
                        } else if (it->m_eYield == GameCore::YIELD_CULTURE) {
                            {
                                const Localization::String label =
                                    Localization::Lookup("LOC_GOODYHUT_LARGE_CULTURE_DESCRIPTION");
                                text = label;
                            }
                            text << iAmount;
                        }
                        const auto kOwningCityID = pkPlot->GetCityAttributes().GetOwningCity();
                        GameCore::Reporting::Event::Send(
                            GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned>(it->m_eYield)),
                            kOwningCityID, pkPlot->GetLocation(), text);
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x2ae2b90
void Districts::OnDistrictConstructed(GameCore::District::Instance* pkDistrict,
    bool originalConstruction) {
    if (!pkDistrict || !pkDistrict->GetPlot()) return;
    if (!pkDistrict->GetDefinition()) return;
    if (pkDistrict->GetOwner() != GetPlayer().GetID()) return;
    if (pkDistrict->GetDefinition()->IsInternalOnly()) return;
    if (!originalConstruction) return;

    CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(pkDistrict->GetType(), pkDistrict->EditCity());
    if (GetPlayer().GetStats().GetNumDistrictsOfType(pkDistrict->GetType(), false, true, true) > 1) return;

    if (pkDistrict->IsSpecialty()) {
        if (!GetFreeBuildingWhenSpecialtyDistrictConstructedExcept(pkDistrict->GetType()) &&
            GetFreeBuildingWhenSpecialtyDistrictConstructed()) {
            GameCore::BuildingTypes eBuilding = static_cast<GameCore::BuildingTypes>(-1);
            int iCheapest = 0x7fffffff;
            for (const auto* const districtBuilding : pkDistrict->GetDefinition()->GetBuildingCollectionReference()) {
                if (districtBuilding->GetCost() >= iCheapest) continue;
                iCheapest = districtBuilding->GetCost();
                GameCore::BuildingTypes eTempBuilding =
                    GameCore::BuildingTypes(districtBuilding->GetCollectionIndex());
                if (GetPlayer().GetCities().CanEverConstruct(eTempBuilding)) eBuilding = eTempBuilding;
            }
            if (eBuilding != GameCore::BuildingTypes(-1)) {
                pkDistrict->EditCity()->EditBuildQueue().CreateBuilding(eBuilding, pkDistrict->GetPlot()->GetLocation(), 100, true, false);
            }
        }
    } else if (!pkDistrict->IsCityCenter() && GetEnvoysNonSpecialty() > 0) {
        EditPlayer().EditInfluence().ChangeTokensToGive(GetEnvoysNonSpecialty());
    }

    if (GetSpecificDistrictGrantEnvoys(pkDistrict->GetType()) > 0)
        EditPlayer().EditInfluence().ChangeTokensToGive(
            GetSpecificDistrictGrantEnvoys(pkDistrict->GetType()));
}

// Linux XP2 RVA 0x2ae0da0
void Districts::SetCanEverZone() {
    const auto& districts = Definitions::GetDistrictDefinitions();
    m_districtBuildMap.edit().clear();
    m_districtBuildMap.edit().resize(districts.GetCount(), GameCore::DistrictTypes(-1));

    const GameCore::CivilizationTypes eCivilization =
        GetPlayer().GetConfiguration().GetCivilizationTypeID();
    const auto& kCivs = Definitions::GetCivilizationDefinitions();
    const GameCore::Definition::CivilizationReference civ =
        kCivs.Find(static_cast<unsigned>(eCivilization));
    const GameCore::LeaderTypes eLeader = GetPlayer().GetConfiguration().GetLeaderTypeID();
    const auto& kLeaders = Definitions::GetLeaderDefinitions();
    const GameCore::Definition::LeaderReference leader =
        kLeaders.Find(static_cast<unsigned>(eLeader));
    if (!civ && !leader) return;

    for (GameCore::Definition::District* const& district : districts) {
        if (m_districtBuildMap.get()[static_cast<size_t>(district->GetCollectionIndex())] !=
            GameCore::DistrictTypes(-1)) continue;
        m_districtBuildMap.edit()[static_cast<size_t>(district->GetCollectionIndex())] =
            GameCore::DistrictTypes(district->GetCollectionIndex());

        const auto* trait = district->GetTraitReference();
        bool bZone = true;
        if (trait) {
            bool hasTrait = false;
            if (civ && civ->GetTraitCollection().Contains(trait)) {
                hasTrait = true;
                const auto& replaces = district->GetReplacesCollection();
                for (const GameCore::Definition::DistrictReplace* const& replaceDef : replaces) {
                    const uint replacedDistrict =
                        replaceDef->GetBaseDistrictReference()->GetCollectionIndex();
                    const uint districtIndex = district->GetCollectionIndex();
                    m_districtBuildMap.edit()[static_cast<size_t>(replacedDistrict)] =
                        GameCore::DistrictTypes(districtIndex);
                }
            } else if (leader && leader->GetTraitCollection().Contains(trait)) {
                hasTrait = true;
                const auto& replaces = district->GetReplacesCollection();
                for (const GameCore::Definition::DistrictReplace* const& replaceDef : replaces) {
                    const uint replacedDistrict =
                        replaceDef->GetBaseDistrictReference()->GetCollectionIndex();
                    const uint districtIndex = district->GetCollectionIndex();
                    m_districtBuildMap.edit()[static_cast<size_t>(replacedDistrict)] =
                        GameCore::DistrictTypes(districtIndex);
                }
            }
            if (!hasTrait) bZone = false;
        }

        const auto& exclusions = district->GetExclusionReference();
        for (const GameCore::Definition::ExcludedDistrict* const& exclusionTraitRefWeak : exclusions) {
            if (!exclusionTraitRefWeak) continue;
            const auto* exclusionTraitRef = exclusionTraitRefWeak->GetTraitReference();
            if (civ && civ->GetTraitCollection().Contains(exclusionTraitRef)) {
                bZone = false;
            } else if (leader && leader->GetTraitCollection().Contains(exclusionTraitRef)) {
                bZone = false;
            }
        }
        if (!bZone)
            m_districtBuildMap.edit()[static_cast<size_t>(district->GetCollectionIndex())] =
                GameCore::DistrictTypes(-1);
    }
}

// Linux XP2 RVA 0x2ae21a0
bool Districts::HasThisRequiredFeatureForSpecialtyDistrict(
    GameCore::FeatureTypes eFeature, GameCore::DistrictTypes eDistrict) const {
    if (eFeature == GameCore::FeatureTypes(-1)) return false;
    if (Rules::Economic::Get().IsSpecialtyDistrict(eDistrict)) return m_aFeatureRequiredForSpecialtyDistricts.get()[static_cast<size_t>(eFeature)] > 0;
    return false;
}

// Linux XP2 RVA 0x2ae27b0
bool Districts::HaveTechAndCivicToZone(GameCore::DistrictTypes eDistrict,
    GameCore::City::Operations::ResultsType* pkResults) const {
    GameCore::TechTypes eNeededTech = static_cast<GameCore::TechTypes>(-1);
    bool bHasNeededTechAndCivic = true;
    if (!HaveTechToZone(eDistrict, &eNeededTech)) {
        bHasNeededTechAndCivic = false;
        if (pkResults) {
            const auto* definition = Definitions::GetTechnologyDefinitions().At(static_cast<unsigned>(eNeededTech));
            Localization::String text = Localization::Lookup("LOC_DISTRICT_REPAIR_MISSING_PREREQ_TECH");
            text << (definition ? definition->GetName() : "");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }

    GameCore::CivicTypes eNeededCivic = static_cast<GameCore::CivicTypes>(-1);
    if (!HaveCivicToZone(eDistrict, &eNeededCivic)) {
        bHasNeededTechAndCivic = false;
        if (pkResults) {
            const auto* definition = Definitions::GetCivicDefinitions().At(static_cast<unsigned>(eNeededCivic));
            Localization::String text = Localization::Lookup("LOC_DISTRICT_REPAIR_MISSING_PREREQ_CIVIC");
            text << (definition ? definition->GetName() : "");
            GameCore::Reporting::AddString(*pkResults, 0x87150719u, text);
        }
    }
    return bHasNeededTechAndCivic;
}

// Linux XP2 RVA 0x2ae2900
int Districts::GetReligionHealRate(const GameCore::Map::Plot::Instance* pkPlot) const {
    int iBestHealRate = 0;
    auto it = m_kDistricts.Begin();
    while (it != m_kDistricts.End()) {
        const auto* definition = Definitions::GetDistrictDefinitions().At(
            static_cast<unsigned>(it->GetType()));
        if (definition->IsAllowsHolyCity() && it->IsComplete()) {
            const auto& districtLocation = it->GetLocation();
            const auto plotLocation = pkPlot->GetLocation();
            if (Context::Globals::GetMap()->GetPlotDistance(districtLocation, plotLocation) <= 1) {
                const int faith = it->GetYieldIncludingBuildings(GameCore::YIELD_FAITH);
                const int healRate = Context::Globals::GetParameters()->RELIGION_HEALING_MULTIPLIER() * faith;
                if (healRate >= iBestHealRate) iBestHealRate = healRate;
            }
        }
        it++;
    }
    return iBestHealRate;
}

// Linux XP2 RVA 0x2ae2a60
GameCore::DistrictTypes Districts::GetMilitaryDomainDistrict(GameCore::DomainTypes eDomain) const {
    const auto& districts = Definitions::GetDistrictDefinitions();
    auto it = districts.begin();
    const auto end = districts.end();
    for (; it != end; ++it) {
        const auto* district = *it;
        if (!district) continue;
        const auto index = district->GetCollectionIndex();
        if (CanEverZone(GameCore::DistrictTypes(index)) &&
            GameCore::Definition::Utility::NameToDomainType(district->GetMilitaryDomainHash()) == eDomain) {
            return GameCore::DistrictTypes(index);
        }
    }
    return GameCore::DistrictTypes(-1);
}

// Linux XP2 RVA 0x2ae2b00
void Districts::OnBuildingConstructed(GameCore::City::Instance* city,
    GameCore::BuildingTypes building, int, bool originalConstruction) {
    if (!city) return;
    if (city->GetOwner() != GetPlayer().GetID()) return;
    const auto* buildingInfo = Definitions::GetBuildingDefinitions().Find(static_cast<unsigned>(building));
    if (!buildingInfo) return;
    const auto* prereqDistrict = buildingInfo->GetPrereqDistrictReference();
    if (!prereqDistrict) return;
    const auto district = GetBuildDistrict(GameCore::DistrictTypes(prereqDistrict->GetCollectionIndex()));
    if (originalConstruction == true)
        CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(district, city);
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

// Linux XP2 RVA 0x2ae2e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateYield & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ae2e70
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictCreateUnit & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ae2ec0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ae2f10
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockTech & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x2ae2f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::DistrictUnlockCivic & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
