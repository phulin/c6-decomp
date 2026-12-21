#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Player/Districts.hpp"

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

#include "RecycledIDContainer.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"

#include "GameCore/Player/DistrictCreateYield.hpp"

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

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x20a11b0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::begin() const {
    return m_kDistricts.begin();
}

// Linux XP2 RVA 0x20a11c0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::end() const {
    return m_kDistricts.end();
}

// Linux XP2 RVA 0x20bd0a0
const GameCore::Player::Districts::DistrictList & Districts::GetList() const {
    return m_kDistricts;
}

// Linux XP2 RVA 0x21433b0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::Begin() const {
    return m_kDistricts.Begin();
}

// Linux XP2 RVA 0x21433c0
RecycledIDContainer<GameCore::District::Instance, 8, 16>::const_iterator Districts::End() const {
    return m_kDistricts.End();
}

// Linux XP2 RVA 0x24243e0
void Districts::ChangeEnvoysNonSpecialty(int iDelta) {
    m_iEnvoysNonSpecialty.edit() += iDelta;
}

// Linux XP2 RVA 0x2424410
void Districts::AddFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature) {
    m_aFeatureRequiredForSpecialtyDistricts.edit()[static_cast<size_t>(eFeature)] += 1;
}

// Linux XP2 RVA 0x2424430
void Districts::RemoveFeatureRequiredForSpecialtyDistricts(GameCore::FeatureTypes eFeature) {
    m_aFeatureRequiredForSpecialtyDistricts.edit()[static_cast<size_t>(eFeature)] += -1;
}

// Linux XP2 RVA 0x2424460
void Districts::AddFreeBuildingWhenSpecialtyDistrictConstructed() {
    m_iFreeBuildingWhenSpecialtyDistrictConstructed.edit() += 1;
}

// Linux XP2 RVA 0x2424480
void Districts::RemoveFreeBuildingWhenSpecialtyDistrictConstructed() {
    m_iFreeBuildingWhenSpecialtyDistrictConstructed.edit() += -1;
}

// Linux XP2 RVA 0x24244b0
void Districts::ChangeFreeBuildingWhenSpecialtyDistrictConstructedExcept(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aFreeBuildingWhenSpecialtyDistrictConstructedExcept.edit()[static_cast<size_t>(eDistrict)] += iDelta;
}

// Linux XP2 RVA 0x24244f0
void Districts::AddDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) {
    m_aDistrictCannotBeBuiltAdjacentToCity.edit()[static_cast<size_t>(eDistrict)] += 1;
}

// Linux XP2 RVA 0x2424510
void Districts::RemoveDistrictCannotBeBuiltAdjacentToCity(GameCore::DistrictTypes eDistrict) {
    m_aDistrictCannotBeBuiltAdjacentToCity.edit()[static_cast<size_t>(eDistrict)] += -1;
}

// Linux XP2 RVA 0x2424540
void Districts::ChangeSpecificDistrictGrantEnvoys(GameCore::DistrictTypes eDistrict, int iDelta) {
    m_aSpecificDistrictGrantEnvoys.edit()[static_cast<size_t>(eDistrict)] += iDelta;
}

// Linux XP2 RVA 0x2428160
uint Districts::GetCount() const {
    return m_kDistricts.Size();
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
    return eDistrict != DistrictTypes::NO_DISTRICT && m_aDistrictCannotBeBuiltAdjacentToCity.get()[static_cast<size_t>(eDistrict)] > 0;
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
    const auto& entries = m_aCreationYields.get();
    for (auto it = entries.begin(); it != entries.end(); ++it) {
        if (district != it->m_eDistrict ||
            (it->m_bMustReplaceImprovement && improvement != it->m_eImprovement)) continue;
        const int scale = it->m_bYieldBasedOnAppeal ? plot->GetAppeal() : 1;
        if (scale <= 0) continue;
        const int amount = static_cast<int>(static_cast<unsigned>(scale) * it->m_iAmount);
        if (amount <= 0) continue;
        yield = it->m_eYield;
        return amount;
    }
    return 0;
}

} // namespace GameCore::Player
