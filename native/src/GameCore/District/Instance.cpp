#include "GameCore/ParentPtr.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariableString.hpp"
#include "AutoVariable/Functions.hpp"
#include <cstring>
#include <algorithm>
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/District/Instance.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildingTypeArray.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Combat/Instance.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Validation.hpp"
#include "Localization/Functions.hpp"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::District {

// Linux XP2 RVA 0x291d4b0
Instance::Instance()
    : m_syncArchive(*this, "District::Instance", AutoVariable::GetSyncManager()),
      m_id("m_id", m_syncArchive),
      m_MarkedForDelete(false),
      m_kLocation("m_kLocation", m_syncArchive),
      m_iCityID("m_iCityID", m_syncArchive),
      m_eDistrictType("m_eDistrictType", m_syncArchive),
      m_aYieldChanges("m_aYieldChanges", m_syncArchive),
      m_aBaseYieldChanges("m_aBaseYieldChanges", m_syncArchive),
      m_aYieldAdjacencyModifiers("m_aYieldAdjacencyModifiers", m_syncArchive),
      m_aYieldAdjacencyMirrors("m_aYieldAdjacencyMirrors", m_syncArchive),
      m_aAppealYieldChanges("m_aAppealYieldChanges", m_syncArchive),
      m_aGreatPersonPointChanges("m_aGreatPersonPointChanges", m_syncArchive),
      m_iGreatPersonPointMultiplier("m_iGreatPersonPointMultiplier", m_syncArchive),
      m_iGreatPersonPointAdder("m_iGreatPersonPointAdder", m_syncArchive),
      m_iTourismChange("m_iTourismChange", m_syncArchive),
      m_iExtraRegionalRange("m_iExtraRegionalRange", m_syncArchive),
      m_iExtraRegionalEntertainment("m_iExtraRegionalEntertainment", m_syncArchive),
      m_iExtraEntertainment("m_iExtraEntertainment", m_syncArchive),
      m_aExtraRegionalYields("m_aExtraRegionalYields", m_syncArchive),
      m_aTourismAdjacencyYieldModifier("m_aTourismAdjacencyYieldModifier", m_syncArchive),
      m_iGarrisonDamage("m_iGarrisonDamage", m_syncArchive),
      m_iOuterDefensesDamage("m_iOuterDefensesDamage", m_syncArchive),
      m_iLastTurnDamaged("m_iLastTurnDamaged", m_syncArchive),
      m_iRemainingAttacks("m_iRemainingAttacks", m_syncArchive),
      m_kProperties("m_kProperties", m_syncArchive),
      m_iCost("m_iCost", m_syncArchive),
      m_bIsComplete("m_bIsComplete", m_syncArchive),
      m_iAirSlotsModifier("m_iAirSlotsModifier", m_syncArchive),
      m_iWithinOneHexEspionageDefenseBonus("m_iWithinOneHexEspionageDefenseBonus", m_syncArchive),
      m_bUnderSiege("m_bUnderSiege", m_syncArchive),
      m_bPillaged("m_bPillaged", m_syncArchive) {
    Initialize();
}

// Linux XP2 RVA 0x291e020
void Instance::Initialize() {
    m_id = uint(-1);
    m_kLocation.edit().SetInvalid();
    m_iCityID = uint(-1);
    m_eDistrictType = DistrictTypes(-1);
    m_iTourismChange = 0;
    m_iExtraRegionalRange = 0;
    m_iExtraRegionalEntertainment = 0;
    m_iExtraEntertainment = 0;
    m_iGarrisonDamage = 0;
    m_iOuterDefensesDamage = 0;
    m_iLastTurnDamaged = -100;
    m_iRemainingAttacks = 0;
    m_iCost = 0;
    m_bIsComplete = false;
    m_aYieldChanges.edit().Reset(0);
    m_aBaseYieldChanges.edit().Reset(0);
    m_aYieldAdjacencyModifiers.edit().Reset(0);
    m_aYieldAdjacencyMirrors.edit().clear();
    m_aExtraRegionalYields.edit().Reset(0);
    m_aTourismAdjacencyYieldModifier.edit().Reset(0);
    m_aGreatPersonPointChanges.edit().clear();
    m_aGreatPersonPointChanges.edit().resize(Definitions::GetGreatPersonClassDefinitions().GetCount(), FixedPoint(0));
    m_iGreatPersonPointMultiplier = 0;
    m_iGreatPersonPointAdder = 0;
    m_iAirSlotsModifier = 0;
    m_iWithinOneHexEspionageDefenseBonus = 0;
    m_bUnderSiege = false;
    m_bPillaged = false;
    m_kCombat.Initialize(this);
    m_syncArchive.getHeader().SetPriority(1);
}

// Linux XP2 RVA 0x291e300
Instance::~Instance() {
    GameEffects::Instance * gameEffects = Context::Globals::GetGame()->GetGameEffects();
    if (gameEffects) {
        GameEffects::Validation validation(*gameEffects);
        validation.Check_NoDistrictReferences(this);
    }
}

// Linux XP2 RVA 0x28bcfc0
FAutoArchive & Instance::GetAutoArchive() {
    return m_syncArchive;
}

} // namespace GameCore::District

// Linux XP2 RVA 0x20bcfa0
bool GameCore::District::Instance::IsMarkedForDelete() const { return m_MarkedForDelete; }

// Linux XP2 RVA 0x2886df0
void GameCore::District::Instance::MarkForDelete() { m_MarkedForDelete = true; }

// Linux XP2 RVA 0x2002c90
const GameCore::PlotCoord & GameCore::District::Instance::GetLocation() const { return m_kLocation.get(); }

// Linux XP2 RVA 0x1fe24b0
bool GameCore::District::Instance::IsComplete() const { return m_bIsComplete.get(); }

// Linux XP2 RVA 0x291eb20
bool GameCore::District::Instance::IsPillaged() const { return m_bPillaged.get(); }

// Linux XP2 RVA 0x1fe57d0
GameCore::DistrictTypes GameCore::District::Instance::GetType() const { return m_eDistrictType.get(); }

// Linux XP2 RVA 0x2b14620
int GameCore::District::Instance::GetGreatPersonPointMultiplier() const { return m_iGreatPersonPointMultiplier.get(); }

// Linux XP2 RVA 0x2b14610
int GameCore::District::Instance::GetGreatPersonPointAdjuster() const { return m_iGreatPersonPointAdder.get(); }

// Linux XP2 RVA 0x2883210
int GameCore::District::Instance::GetTourismChange() const { return m_iTourismChange.get(); }

// Linux XP2 RVA 0x288c750
int GameCore::District::Instance::GetExtraRegionalRange() const { return m_iExtraRegionalRange.get(); }

// Linux XP2 RVA 0x288c760
int GameCore::District::Instance::GetExtraRegionalEntertainment() const { return m_iExtraRegionalEntertainment.get(); }

// Linux XP2 RVA 0x288c770
int GameCore::District::Instance::GetExtraEntertainment() const { return m_iExtraEntertainment.get(); }

// Linux XP2 RVA 0x2bea3d0
int GameCore::District::Instance::GetWithinOneHexEspionageDefenseBonus() const { return m_iWithinOneHexEspionageDefenseBonus.get(); }

// Linux XP2 RVA 0x2872110
int GameCore::District::Instance::GetLastTurnDamaged() const { return m_iLastTurnDamaged.get(); }

// Linux XP2 RVA 0x28602a0
GameCore::District::Combat & GameCore::District::Instance::GetCombat() { return m_kCombat; }

// Linux XP2 RVA 0x285f7b0
int GameCore::District::Instance::GetCost() const { return m_iCost.get(); }

// Linux XP2 RVA 0x2cac010
const ::Data::TypedVariantMap & GameCore::District::Instance::GetDynamicProperties() const { return m_kProperties.get(); }

namespace GameCore::District {

// Linux XP2 RVA 0x2420ec0
void Instance::ChangeYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x21d5870
int Instance::GetYieldChange(GameCore::YieldTypes eYield) const {
    return m_aYieldChanges.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420d10
void Instance::ChangeBaseYieldChange(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aBaseYieldChanges.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x21d5890
int Instance::GetBaseYieldChange(GameCore::YieldTypes eYield) const {
    return m_aBaseYieldChanges.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420f00
void Instance::ChangeAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    auto& value = m_aYieldAdjacencyModifiers.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x29218c0
int Instance::GetAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    return m_aYieldAdjacencyModifiers.get()[int(eYield)];
}

// Linux XP2 RVA 0x291f2d0
void Instance::SetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xValue) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return;
    m_aGreatPersonPointChanges.edit()[index] = xValue;
}

// Linux XP2 RVA 0x291f320
void Instance::ChangeGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint xChange) {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return;
    m_aGreatPersonPointChanges.edit()[index] += xChange;
}

// Linux XP2 RVA 0x291f370
GameCore::FixedPoint Instance::GetGreatPersonPointChange(GameCore::GreatPersonClassTypes eClass) const {
    const int index = static_cast<int>(eClass);
    if (index < 0 || index >= static_cast<int>(m_aGreatPersonPointChanges.get().size())) return FixedPoint(0);
    return m_aGreatPersonPointChanges.get()[index];
}

// Linux XP2 RVA 0x2428860
void Instance::ChangeGreatPersonPointMultiplier(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointMultiplier = static_cast<int>(unsigned(m_iGreatPersonPointMultiplier.get()) + delta);
}

// Linux XP2 RVA 0x24288a0
void Instance::ChangeGreatPersonPointAdjuster(GameCore::FixedPoint xChange) {
    const int delta = xChange.AsInt();
    m_iGreatPersonPointAdder = static_cast<int>(unsigned(m_iGreatPersonPointAdder.get()) + delta);
}

// Linux XP2 RVA 0x2420e50
void Instance::ChangeTourismChange(int iDelta) {
    m_iTourismChange = static_cast<int>(unsigned(m_iTourismChange.get()) + iDelta);
}

// Linux XP2 RVA 0x2420db0
void Instance::ChangeExtraRegionalRange(int iDelta) {
    m_iExtraRegionalRange = static_cast<int>(unsigned(m_iExtraRegionalRange.get()) + iDelta);
}

// Linux XP2 RVA 0x2420d80
void Instance::ChangeExtraRegionalEntertainment(int iDelta) {
    m_iExtraRegionalEntertainment = static_cast<int>(unsigned(m_iExtraRegionalEntertainment.get()) + iDelta);
}

// Linux XP2 RVA 0x2420d50
void Instance::ChangeExtraEntertainment(int iDelta) {
    m_iExtraEntertainment = static_cast<int>(unsigned(m_iExtraEntertainment.get()) + iDelta);
}

// Linux XP2 RVA 0x291f3c0
void Instance::SetExtraRegionalYield(GameCore::YieldTypes eYield, int iValue) {
    if ((int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES))
        m_aExtraRegionalYields.edit()[int(eYield)] = iValue;
}

// Linux XP2 RVA 0x291f400
void Instance::ChangeExtraRegionalYield(GameCore::YieldTypes eYield, int iDelta) {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return;
    auto& value = m_aExtraRegionalYields.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x291f440
int Instance::GetExtraRegionalYield(GameCore::YieldTypes eYield) const {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return 0;
    return m_aExtraRegionalYields.get()[int(eYield)];
}

// Linux XP2 RVA 0x291f470
void Instance::ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield, int iDelta) {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return;
    auto& value = m_aTourismAdjacencyYieldModifier.edit()[int(eYield)];
    value = static_cast<int>(unsigned(value) + iDelta);
}

// Linux XP2 RVA 0x291f4b0
int Instance::GetTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    if (!(int(eYield) >= 0 && int(eYield) < NUM_YIELD_TYPES)) return 0;
    return m_aTourismAdjacencyYieldModifier.get()[int(eYield)];
}

// Linux XP2 RVA 0x2420e80
void Instance::ChangeWithinOneHexEspionageDefenseBonus(int iDelta) {
    m_iWithinOneHexEspionageDefenseBonus = static_cast<int>(unsigned(m_iWithinOneHexEspionageDefenseBonus.get()) + iDelta);
}

// Linux XP2 RVA 0x2420cc0
void Instance::ChangeAirSlotsModifier(int iDelta) {
    m_iAirSlotsModifier = static_cast<int>(unsigned(m_iAirSlotsModifier.get()) + iDelta);
}

// Linux XP2 RVA 0x21a36c0
uint Instance::GetID() const {
    return m_id.get();
}

// Linux XP2 RVA 0x2002ca0
bool Instance::HasWalls() const {
    return GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) < GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
}

// Linux XP2 RVA 0x21433e0
bool Instance::CanAttack() const {
    return GetAttackStrength(false) > FixedPoint(0);
}

// Linux XP2 RVA 0x281e5c0
bool Instance::HasRemainingAttacks() const {
    return m_iRemainingAttacks.get() > 0;
}

// Linux XP2 RVA 0x28606f0
void Instance::SetCost(int iNewValue) {
    m_iCost = iNewValue;
}

// Linux XP2 RVA 0x2886dc0
void Instance::SetPillaged(bool bPillaged) {
    m_bPillaged = bPillaged;
}

// Linux XP2 RVA 0x291d3b0
GameCore::Player::DistrictID Instance::GetComponentID() const {
    return Player::DistrictID(GetPlot()->GetOwner(), m_id.get());
}

// Linux XP2 RVA 0x291e640
const GameCore::Map::Plot::Instance * Instance::GetPlot() const {
    return Context::Globals::GetMap()->GetPlot(GetLocation());
}

// Linux XP2 RVA 0x291e670
GameCore::PlayerTypes Instance::GetOwner() const {
    return GetPlot()->GetOwner();
}

// Linux XP2 RVA 0x291e680
bool Instance::IsBarbarian() const {
    return Context::Globals::GetPlayer(GetOwner()).IsBarbarian();
}

// Linux XP2 RVA 0x291e730
GameCore::IDType Instance::GetCityID() const {
    return m_iCityID.get();
}

// Linux XP2 RVA 0x291eb70
bool Instance::IsSpecialty() const {
    return Rules::Economic::Get().IsSpecialtyDistrict(GetType());
}

// Linux XP2 RVA 0x291f1a0
void Instance::AddAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange) {
    const AppealYieldChange row{eYield, iRequiredAppeal, iYieldChange};
    m_aAppealYieldChanges.edit().push_back(row);
}

// Linux XP2 RVA 0x291f5a0
int Instance::GetAirSlots() const {
    return static_cast<int>(unsigned(GetDefinition()->GetAirSlots()) + m_iAirSlotsModifier.get());
}

// Linux XP2 RVA 0x291f5c0
GameCore::Definition::DistrictReference Instance::GetDefinition() const {
    return Definitions::GetDistrictDefinitions().At(uint(m_eDistrictType.get()));
}

// Linux XP2 RVA 0x291f660
bool Instance::IsDefensible() const {
    bool defensible = true;
    if (!IsCityCenter()) {
        if (GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0 || !IsComplete() || IsPillaged())
            defensible = false;
    }
    return defensible;
}

// Linux XP2 RVA 0x291f920
bool Instance::HasMaxDamage() const {
    return GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) >= GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
}

// Linux XP2 RVA 0x29204f0
bool Instance::HasGarrisonedUnit() const {
    if (!IsComplete()) return false;
    if (GetDefinition()->IsInternalOnly()) return false;
    const auto* unit = GameCore::Combat::Manager::GetBestDefender(GetLocation(), PlayerTypes::NO_PLAYER,
        PlayerTypes::NO_PLAYER, nullptr, 0);
    if (unit && unit->IsCombat()) return true;
    return false;
}

// Linux XP2 RVA 0x2920550
const GameCore::Unit::Instance * Instance::GetGarrisonedUnit() const {
    if (!IsComplete()) return nullptr;
    if (GetDefinition()->IsInternalOnly()) return nullptr;
    const auto * pkUnit = GameCore::Combat::Manager::GetBestDefender(GetLocation(), PlayerTypes::NO_PLAYER,
        PlayerTypes::NO_PLAYER, nullptr, 0);
    if (pkUnit && pkUnit->IsCombat()) return pkUnit;
    return nullptr;
}

// Linux XP2 RVA 0x2920240
bool Instance::IsBesieged() const {
    const GameCore::Map::Instance * pkMap = Context::Globals::GetMap();
    const GameCore::Player::Instance & kOwner = Context::Globals::GetPlayer(GetOwner());
    const GameCore::City::Instance * pkCity = GetCity();
    bool bBesieged = true;
    if (pkCity && pkCity->GetCombat().HasSiegeProtection()) {
        bBesieged = false;
    } else {
        const GameCore::Unit::Instance * pkDefender = GameCore::Combat::Manager::GetBestDefender(
            GetLocation(), PlayerTypes::NO_PLAYER, GetOwner(), nullptr, 1);
        if (!pkDefender) {
            const GameCore::Map::UnitContainer & kUnits = pkMap->GetUnits();
            const auto & unitAbilities = Definitions::GetUnitAbilityDefinitions();
            const UnitAbilityTypes eAutoSiegeAbility =
                static_cast<UnitAbilityTypes>(unitAbilities.FindIndex("ABILITY_AUTO_SIEGE"));
            for (int i = 0; i < 6; ++i) {
                const auto * pkAdjacentPlot = pkMap->GetAdjacentPlot(GetLocation(), DirectionTypes(i));
                if (!pkAdjacentPlot) continue;
                if (!pkAdjacentPlot->GetLocation().IsValid() || pkAdjacentPlot->IsImpassable()) continue;
                const GameCore::Map::ComponentIDFixedVector & kUnitList =
                    kUnits.GetUnits(pkAdjacentPlot->GetLocation(), uint(0));
                for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kUnitList.begin();
                     itr != kUnitList.end(); ++itr) {
                    if (!itr->IsValid()) continue;
                    const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(itr->GetOwner());
                    GameCore::Unit::Instance * pkUnit = kPlayer.GetUnits().Find(itr->GetID());
                    if (pkUnit && pkUnit->HasAbility(eAutoSiegeAbility) && kOwner.IsAtWarWith(kPlayer.GetID()))
                        return true;
                }
                if (!GameCore::Combat::Manager::IsEnemyOrZOC(GetOwner(), pkAdjacentPlot->GetLocation()))
                    bBesieged = false;
            }
        }
    }
    return bBesieged;
}

// Linux XP2 RVA 0x2920650
GameCore::BuildingTypes Instance::GetFirstPillagableBuilding() const {
    const GameCore::Definition::BuildingCollection & buildings = Definitions::GetBuildingDefinitions();
    if (GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0) return static_cast<BuildingTypes>(-1);
    const auto * pkDefinition = Definitions::GetDistrictDefinitions().At(uint(GetType()));
    if (pkDefinition->IsInternalOnly()) return static_cast<BuildingTypes>(-1);

    const auto * pkCity = GetCity();
    GameCore::City::BuildingTypeArray kBuildingList;
    pkCity->GetBuildings().GetBuildingsAtLocation(GetPlot()->GetIndex(), kBuildingList);
    BuildingTypes eReturnValue = static_cast<BuildingTypes>(-1);
    int iMaxCost = -1;
    for (BuildingTypes it : kBuildingList) {
        BuildingTypes eBuilding = it;
        if (pkCity->GetBuildings().IsPillaged(eBuilding)) continue;
        int iCost = buildings.At(uint(eBuilding))->GetCost();
        const int iPreviousMaxCost = iMaxCost;
        if (iCost >= iMaxCost) iMaxCost = iCost;
        if (iCost > iPreviousMaxCost) eReturnValue = eBuilding;
    }
    return eReturnValue;
}

// Linux XP2 RVA 0x29207a0
int Instance::GetAirUnitCount() const {
    const auto & kChildren = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    int iUnitCount = 0;
    for (auto it = kChildren.begin(); it != kChildren.end(); ++it) {
        if (it->GetType() != Player::ComponentID::UNIT) continue;
        const auto & pkPlayer = Context::Globals::GetPlayer(GetOwner());
        const auto & pkPlayerUnits = pkPlayer.GetUnits();
        Unit::Instance * pkUnit = pkPlayerUnits.Find(it->GetID());
        if (pkUnit && pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR) ++iUnitCount;
    }
    return iUnitCount;
}

// Linux XP2 RVA 0x2920880
bool Instance::GetAirUnits(GameCore::District::Instance::ComponentIDArray & kUnitList) const {
    const auto & kChildArray = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    for (auto it = kChildArray.begin(); it != kChildArray.end(); ++it) {
        if (it->GetType() != Player::ComponentID::UNIT) continue;
        const auto & pkPlayer = Context::Globals::GetPlayer(GetOwner());
        const auto & pkPlayerUnits = pkPlayer.GetUnits();
        const GameCore::Unit::Instance * pkUnit = pkPlayerUnits.Find(it->GetID());
        if (pkUnit && pkUnit->GetDomain() == DomainTypes::DOMAIN_AIR)
            kUnitList.push_back(pkUnit->GetComponentID());
    }
    return kUnitList.size() != 0;
}

// Linux XP2 RVA 0x2920ab0
void Instance::SetCity(GameCore::City::Instance * pCity) {
    m_iCityID = pCity->GetID();
}

// Linux XP2 RVA 0x2920ae0
void Instance::SetCityID(GameCore::IDType idCity) {
    m_iCityID = idCity;
}

// Linux XP2 RVA 0x2921a40
void Instance::SetLastTurnDamaged(int iTurn) {
    m_iLastTurnDamaged = iTurn;
}

// Linux XP2 RVA 0x2ae3f10
void Instance::SetLocation(int iX, int iY) {
    m_kLocation.edit().x = iX;
    m_kLocation.edit().y = iY;
}

// Linux XP2 RVA 0x2ae3f40
void Instance::SetType(GameCore::DistrictTypes eType) {
    m_eDistrictType = eType;
}

// Linux XP2 RVA 0x2c9f260
int Instance::GetX() const {
    return m_kLocation.get().x;
}

// Linux XP2 RVA 0x2c9f270
int Instance::GetY() const {
    return m_kLocation.get().y;
}

// Linux XP2 RVA 0x291e6f0
const GameCore::City::Instance * Instance::GetCity() const {
    const auto owner = GetPlot()->GetOwner();
    if (owner == PlayerTypes::NO_PLAYER) return nullptr;
    return Context::Globals::GetPlayer(owner).GetCities().Find(m_iCityID.get());
}

// Linux XP2 RVA 0x291e780
void Instance::SetComplete(bool bState, bool bOriginalCompletion) {
    m_bIsComplete = bState;
    if (!bState) return;
    if (!Context::Globals::GetGame()) return;
    const GameCore::City::Instance * pkCity = GetCity();
    if (!pkCity) return;

    GameCore::Player::Instance & kPlayer = Context::Globals::EditPlayer(GetOwner());
    GameCore::City::Instance * pkEditCity = EditCity();
    kPlayer.GetSignals().OnDistrictCreatedInCity.Dispatch(GetType(), pkEditCity->GetID());
    Context::Globals::GetGame()->GetSignals().OnDistrictConstructed.Dispatch(this, bOriginalCompletion);

    const auto * pkDefinition = Definitions::GetDistrictDefinitions().At(uint(GetType()));
    uint32 districtHash = pkDefinition->GetTypeHash();
    uint32 foundDistrictHash;
    const GameCore::Player::UnitHashCountHashMap * startUnits =
        kPlayer.GetUnits().GetAddOnDistrictFounding(districtHash, &foundDistrictHash);
    if (!startUnits) return;
    for (GameCore::Player::UnitHashCountHashMap::const_iterator startUnitIter = startUnits->begin();
         startUnitIter != startUnits->end(); ++startUnitIter) {
        if (startUnitIter->second == 0) continue;
        uint32 startUnitHash = startUnitIter->first;
        GameCore::Game::GreatPeople & greatPeopleManager = GameCore::Game::GreatPeople::Edit();
        GameCore::GreatPersonClassTypes greatPersonClass =
            greatPeopleManager.GreatPersonClassTypeForUnitHash(startUnitHash);
        if (greatPersonClass != GameCore::GreatPersonClassTypes(-1)) {
            greatPeopleManager.AwardFreePersonByClass(pkEditCity->GetOwner(), greatPersonClass);
        } else {
            const auto * unitDef = Definitions::GetUnitDefinitions().Find(startUnitHash);
            if (unitDef) {
                GameCore::UnitTypes eUnitType = static_cast<GameCore::UnitTypes>(unitDef->GetCollectionIndex());
                const GameCore::UnitTypes eBuildUnit = kPlayer.GetUnits().GetBuildUnit(eUnitType);
                GameCore::PlotCoord initialSpawnLocation = GetLocation();
                uint uiTargetUnitMapLayer = Rules::Placement::GetInstance().GetDefaultMapLayer(eBuildUnit);
                const auto & kMap = *Context::Globals::GetMap();
                const auto & kUnitManager = GameCore::Unit::Manager::Get();
                const GameCore::Map::ComponentIDFixedVector & kDistrictUnits =
                    kMap.GetUnits().GetUnits(initialSpawnLocation, uiTargetUnitMapLayer);
                const GameCore::Unit::Instance * interferingUnit = nullptr;
                for (GameCore::Map::ComponentIDFixedVector::const_iterator itr = kDistrictUnits.begin();
                     itr != kDistrictUnits.end(); ++itr) {
                    const GameCore::Unit::Instance * pUnit = GameCore::Unit::CManager::GetUnit(*itr);
                    if (pUnit && kUnitManager.AreSameFormationClass(eBuildUnit, pUnit->GetType())) {
                        interferingUnit = pUnit;
                        break;
                    }
                }
                if (interferingUnit) {
                    const auto * validPlotForNewUnit = GameCore::Unit::Placement::FindAlternateLocation(
                        interferingUnit, initialSpawnLocation, 1, false,
                        [](const GameCore::Map::Plot::Instance *, const GameCore::Unit::Instance *,
                           const GameCore::Definition::Unit *) { return true; });
                    if (validPlotForNewUnit) initialSpawnLocation = validPlotForNewUnit->GetLocation();
                }
                GameCore::City::Manager::CreateUnit(pkEditCity, eBuildUnit, initialSpawnLocation,
                    MilitaryFormationTypes::STANDARD_MILITARY_FORMATION, false);
            }
        }
        kPlayer.EditUnits().ChangeAddOnDistrictFounding(foundDistrictHash, startUnitIter->first, -1);
    }
}

// Linux XP2 RVA 0x291e740
GameCore::City::Instance * Instance::EditCity() {
    const auto owner = GetPlot()->GetOwner();
    if (owner == PlayerTypes::NO_PLAYER) return nullptr;
    return Context::Globals::GetPlayer(owner).GetCities().Find(m_iCityID.get());
}

// Linux XP2 RVA 0x291e6a0
bool Instance::IsCityCenter() const {
    const auto* city = GetCity();
    return city && GetLocation() == city->GetLocation();
}

// Linux XP2 RVA 0x291eb30
uint32 Instance::GetTypeHash() const {
    const auto* def = Definitions::GetDistrictDefinitions().At(uint(GetType()));
    return def ? def->GetTypeHash() : 0;
}

// Linux XP2 RVA 0x2920a90
const char * Instance::GetName() const {
    const auto* def = GetDefinition();
    return def ? def->GetName() : "Unknown Unit";
}

// Linux XP2 RVA 0x291eba0
int Instance::GetYield(GameCore::YieldTypes eYield) const {
    const auto base = GetBaseYield(eYield);
    return static_cast<int>(unsigned(base) + GetAdjacencyYield(eYield, true));
}

// Linux XP2 RVA 0x291ee40
int Instance::GetYieldIncludingBuildings(GameCore::YieldTypes eYield) const {
    int iAmount = GetYield(eYield);
    const GameCore::City::Instance * city = GetCity();
    if (!city) return iAmount;

    const Definition::BuildingCollection & kBuildings = Definitions::GetBuildingDefinitions();
    for (int iI = 0; iI < static_cast<int>(kBuildings.GetCount()); ++iI) {
        const auto eBuilding = static_cast<BuildingTypes>(iI);
        if (!city->GetBuildings().HasBuilding(eBuilding)) continue;
        if (city->GetBuildings().IsPillaged(eBuilding)) continue;
        if (city->GetBuildings().GetBuildingLocation(eBuilding) != GetPlot()->GetIndex()) continue;
        for (const auto * yieldChange : kBuildings.At(uint(eBuilding))->GetYieldChanges()) {
            if (yieldChange && static_cast<int>(yieldChange->GetYieldReference()->GetCollectionIndex()) == int(eYield))
                iAmount += yieldChange->GetYieldChange();
        }
    }
    return iAmount;
}

// Linux XP2 RVA 0x291ed00
int Instance::GetAdjacencyYield(GameCore::YieldTypes eYield, bool bIncludeMultipliers) const {
    if (IsPillaged()) return 0;
    const auto& yields = Context::Globals::GetMap()->GetImprovementYields();
    const auto type = GetType();
    unsigned value = yields.GetYieldFrom(type, eYield, GetPlot(), nullptr);
    value += GetBaseYieldChange(eYield);
    value += GetAppealYield(eYield);
    if (bIncludeMultipliers) {
        const int modifier = GetAdjacencyYieldModifier(eYield);
        if (modifier) return static_cast<int>(value * (100u + modifier)) / 100;
    }
    return static_cast<int>(value);
}

// Linux XP2 RVA 0x291ebd0
int Instance::GetBaseYield(GameCore::YieldTypes eYield) const {
    if (IsPillaged()) return 0;
    unsigned total = GetYieldChange(eYield);
    for (const auto& row : m_aYieldAdjacencyMirrors.get()) {
        if (row.m_eYieldToGrant != eYield) continue;
        const auto& yields = Context::Globals::GetMap()->GetImprovementYields();
        const auto type = GetType();
        const auto source = row.m_eYieldToMirror;
        unsigned value = yields.GetYieldFrom(type, source, GetPlot(), nullptr);
        value += GetBaseYieldChange(source);
        value += GetAppealYield(source);
        const int modifier = GetAdjacencyYieldModifier(source);
        total += modifier ? static_cast<int>(value * (100u + modifier)) / 100 : static_cast<int>(value);
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x291edc0
int Instance::GetAppealYield(GameCore::YieldTypes eYield) const {
    unsigned total = 0;
    for (const auto& row : m_aAppealYieldChanges.get())
        if (row.m_eYield == eYield && GetPlot()->GetAppeal() >= row.m_iRequiredAppeal)
            total += row.m_iYieldChange;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x291efb0
void Instance::AddYieldAdjacencyBonusMirror(GameCore::YieldTypes eYieldToMirror, GameCore::YieldTypes eYieldToGrant) {
    auto it = eastl::find_if(m_aYieldAdjacencyMirrors.edit().begin(), m_aYieldAdjacencyMirrors.edit().end(),
        [eYieldToMirror, eYieldToGrant](const AdjacencyBonusMirror& row) {
            return row.m_eYieldToMirror == eYieldToMirror && row.m_eYieldToGrant == eYieldToGrant;
        });
    if (it != m_aYieldAdjacencyMirrors.edit().end()) {
        it->m_iMirrorCount = static_cast<int>(unsigned(it->m_iMirrorCount) + 1);
        return;
    }
    AdjacencyBonusMirror row;
    row.m_eYieldToGrant = eYieldToGrant;
    row.m_eYieldToMirror = eYieldToMirror;
    row.m_iMirrorCount = 1;
    m_aYieldAdjacencyMirrors.edit().push_back(row);
}

// Linux XP2 RVA 0x291f0b0
void Instance::RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes eYieldToMirror, GameCore::YieldTypes eYieldToGrant) {
    auto it = eastl::find_if(m_aYieldAdjacencyMirrors.edit().begin(), m_aYieldAdjacencyMirrors.edit().end(),
        [eYieldToMirror, eYieldToGrant](const AdjacencyBonusMirror& row) {
            return row.m_eYieldToMirror == eYieldToMirror && row.m_eYieldToGrant == eYieldToGrant;
        });
    if (it == m_aYieldAdjacencyMirrors.edit().end()) return;
    const int count = it->m_iMirrorCount;
    it->m_iMirrorCount = static_cast<int>(unsigned(count) - 1);
    if (count <= 1) {
        m_aYieldAdjacencyMirrors.edit().erase(it);
    }
}

// Linux XP2 RVA 0x291f1d0
void Instance::RemoveAppealYieldChange(GameCore::YieldTypes eYield, int iRequiredAppeal, int iYieldChange) {
    auto it = eastl::find_if(m_aAppealYieldChanges.edit().begin(), m_aAppealYieldChanges.edit().end(),
        [eYield, iRequiredAppeal, iYieldChange](const AppealYieldChange& row) {
            return row.m_eYield == eYield && row.m_iRequiredAppeal == iRequiredAppeal &&
                row.m_iYieldChange == iYieldChange;
        });
    if (it != m_aAppealYieldChanges.edit().end())
        if (it != m_aAppealYieldChanges.edit().end())
            m_aAppealYieldChanges.edit().erase(it);
}

// Linux XP2 RVA 0x291f4e0
int Instance::GetAllCalculatedTourismAdjacencyYieldModifier() const {
    unsigned total = 0;
    for (int i = 0; i < NUM_YIELD_TYPES; ++i)
        if (CalculateTourismAdjacencyYieldModifier(YieldTypes(i)) > 0)
            total += CalculateTourismAdjacencyYieldModifier(YieldTypes(i));
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x291f540
int Instance::CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes eYield) const {
    if (GetTourismAdjacencyYieldModifier(eYield) <= 0) return 0;
    const unsigned yield = GetAdjacencyYield(eYield, true);
    return static_cast<int>(yield * GetTourismAdjacencyYieldModifier(eYield)) / 100;
}

// Linux XP2 RVA 0x291f5e0
GameCore::DomainTypes Instance::GetMilitaryDomain() const {
    const auto* def = GetDefinition();
    if (!def) return DomainTypes::NO_DOMAIN;
    if (!std::strcmp(def->GetMilitaryDomain(), "DOMAIN_LAND")) return DomainTypes::DOMAIN_LAND;
    if (!std::strcmp(def->GetMilitaryDomain(), "DOMAIN_SEA")) return DomainTypes::DOMAIN_SEA;
    if (!std::strcmp(def->GetMilitaryDomain(), "DOMAIN_AIR")) return DomainTypes::DOMAIN_AIR;
    return DomainTypes::NO_DOMAIN;
}

// Linux XP2 RVA 0x291f6b0
int Instance::GetMaxDamage(GameCore::DefenseTypes eDefenseType) const {
    const auto* def = GetDefinition();
    if (!def) return 0;
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON) {
        if (!def->GetHitPoints().IsValid()) return 0;
        return def->GetHitPoints().Get();
    }
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_OUTER &&
        GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0)
        return GetCity()->GetCombat().GetOuterDefenseHitPoints();
    return 0;
}

// Linux XP2 RVA 0x291f760
int Instance::GetDamage(GameCore::DefenseTypes eDefenseType) const {
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_OUTER) return m_iOuterDefensesDamage.get();
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON) return m_iGarrisonDamage.get();
    return 0;
}

// Linux XP2 RVA 0x291f790
void Instance::SetDamage(GameCore::DefenseTypes eDefenseType, int iNewValue) {
    const int value = Utilities::Range(iNewValue, 0, GetMaxDamage(eDefenseType));
    if (eDefenseType != DefenseTypes::DISTRICT_DEFENSE_GARRISON &&
        eDefenseType != DefenseTypes::DISTRICT_DEFENSE_OUTER) return;
    int old;
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON) {
        old = m_iGarrisonDamage.get();
        m_iGarrisonDamage = value;
    } else {
        old = m_iOuterDefensesDamage.get();
        m_iOuterDefensesDamage = value;
    }
    if (old != value)
        Reporting::Event::Send(Reporting::Event::Type(0xf74afc79, uint(eDefenseType)), GetComponentID(), value, old);
}

// Linux XP2 RVA 0x291f840
void Instance::ChangeDamage(GameCore::DefenseTypes eDefenseType, int iChange, GameCore::PlayerTypes eAttackingPlayer) {
    if (eDefenseType == DefenseTypes::DISTRICT_DEFENSE_GARRISON && eAttackingPlayer != PlayerTypes::NO_PLAYER &&
        !Player::Manager::GetInstance().GetPlayer(eAttackingPlayer).IsMajor() && IsCityCenter() &&
        !Rules::Players::Get().CanRaze(GetCity(), eAttackingPlayer)) {
        const unsigned maximum = GetMaxDamage(eDefenseType);
        iChange = std::min(iChange, static_cast<int>(maximum - GetDamage(eDefenseType) - 1));
    }
    SetDamage(eDefenseType, static_cast<int>(unsigned(GetDamage(eDefenseType)) + iChange));
    if (iChange > 0) SetLastTurnDamaged(Context::Globals::GetGame()->GetCurrentGameTurn());
}

// Linux XP2 RVA 0x291f950
GameCore::FixedPoint Instance::GetBaseDefenseStrength() const {
    FixedPoint xStrength(0);
    const auto * const pkDefinition = GetDefinition();
    if (pkDefinition && pkDefinition->GetHitPoints().IsValid() && pkDefinition->GetHitPoints().Get() > 0) {
        const auto & kOwningPlayer = Context::Globals::GetPlayer(GetOwner());
        GameCore::PlayerTypes eStrengthPlayer = GetOwner();
        if (kOwningPlayer.IsFreeCities()) eStrengthPlayer = GetCity()->GetOriginalOwner();
        const FixedPoint xMilitiaModifier(Context::Globals::GetParameters()->COMBAT_GARRISON_MILITIA_MODIFIER());
        xStrength = FixedPoint(Context::Globals::GetPlayer(eStrengthPlayer).GetStats().GetMaxMeleeStrengthTrained()) - xMilitiaModifier;
    }
    return xStrength;
}

// Linux XP2 RVA 0x291fa60
GameCore::FixedPoint Instance::GetBaseDefenseStrengthModifiers(GameCore::Combat::Results * pkResults,
                                                                 bool bIgnoreDefensiveUnit) const {
    FixedPoint xStrength(0);
    FixedPoint xBaseStrength = GetBaseDefenseStrength();
    const auto * const pkDefinition = GetDefinition();
    if (!pkDefinition || !pkDefinition->GetHitPoints().IsValid() || pkDefinition->GetHitPoints().Get() <= 0)
        return xStrength;

    auto * pkUnit = GameCore::Combat::Manager::GetBestDefender(GetLocation(), PlayerTypes::NO_PLAYER,
        PlayerTypes::NO_PLAYER, nullptr, 0x10);
    if (pkUnit && !bIgnoreDefensiveUnit) {
        FixedPoint xUnitStrength(pkUnit->GetCombat(false));
        const int iDamage = pkUnit->GetDamage() * 100 / Context::Globals::GetParameters()->COMBAT_MAX_HIT_POINTS();
        auto & kCombatRules = Rules::Combat::Get();
        const int iStrengthReductionForDamageModifier = pkUnit->GetCombatModifiers().GetStrengthReductionForDamageModifier();
        const FixedPoint xStrengthReduction = kCombatRules.GetStrengthReductionForDamage(
            iDamage, iStrengthReductionForDamageModifier, -1, pkResults);
        xUnitStrength -= xStrengthReduction;
        if (xUnitStrength > xBaseStrength) {
            xStrength = xUnitStrength - xBaseStrength;
            if (pkResults && xStrength.Round() > 0) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_GARRISONED_UNIT_BONUS");
                szString << xStrength.Round();
                szString << Localization::Lookup(pkUnit->GetName());
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::PreviewTextType(6), szString);
            }
        }
    }

    if (HasWalls()) {
        const auto & kBuildingDefinitions = Definitions::GetBuildingDefinitions();
        int iStrMod = 0;
        for (int iI = 0; iI < static_cast<int>(kBuildingDefinitions.GetCount()); ++iI) {
            const auto eBuilding = static_cast<BuildingTypes>(iI);
            if (GetCity()->GetBuildings().HasBuilding(eBuilding))
                iStrMod += kBuildingDefinitions.At(uint(eBuilding))->GetOuterDefenseStrength();
        }
        if (iStrMod > 0) {
            int iOuterDefenseStrengthModifier = GetCity()->GetCombat().GetOuterDefenseStrengthModifier();
            xStrength += FixedPoint(iStrMod + iOuterDefenseStrengthModifier);
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_WALLS_BONUS");
                szString << iStrMod;
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::PreviewTextType(6), szString);
                if (iOuterDefenseStrengthModifier > 0) {
                    Localization::String szEnhancedWalls = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_ENHANCED_WALLS_BONUS");
                    szEnhancedWalls << iOuterDefenseStrengthModifier;
                    pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                        ::GameCore::Combat::Member::PreviewTextType(6), szEnhancedWalls);
                }
            }
        }
    }

    FixedPoint xBonusFromDistricts(0);
    int iBonusFromDistricts = 0;
    const GameCore::Definition::DistrictCollection & kDistricts = Definitions::GetDistrictDefinitions();
    const auto & kPlayerDistricts = Context::Globals::GetPlayer(GetOwner()).GetDistricts();
    const auto & kCityDistricts = GetCity()->GetDistricts();
    for (auto it = kCityDistricts.Begin(); it != kCityDistricts.End(); ++it) {
        auto * pkDistrict = kPlayerDistricts.Find(*it);
        if (!pkDistrict || !pkDistrict->IsComplete() || pkDistrict->IsPillaged()) continue;
        const auto * pkDistrictDefinition = kDistricts.Find(pkDistrict->GetTypeHash());
        iBonusFromDistricts += pkDistrictDefinition->GetCityStrengthModifier();
    }
    if (iBonusFromDistricts > 0) {
        const FixedPoint xDistrictBonus(iBonusFromDistricts);
        xStrength += xDistrictBonus;
        if (pkResults) {
            Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_STRENGTH_BONUS");
            szString << iBonusFromDistricts;
            pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                ::GameCore::Combat::Member::PreviewTextType(6), szString);
        }
    }

    const auto & kPlayerInfluence = Context::Globals::GetPlayer(GetOwner()).GetInfluence();
    if (kPlayerInfluence.CanReceiveInfluence()) {
        int iHighestEnvoyCount = kPlayerInfluence.GetMostTokensReceived();
        if (iHighestEnvoyCount > 0) {
            const auto * pkParameters = Context::Globals::GetParameters();
            FixedPoint xStrFromInfluence = FixedPoint(iHighestEnvoyCount) * FixedPoint(pkParameters->COMBAT_STRENGTH_FROM_ENVOYS());
            xStrength += xStrFromInfluence;
            if (pkResults && xStrFromInfluence > FixedPoint(0)) {
                Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_ENVOY_STRENGTH_BONUS");
                szString << xStrFromInfluence.AsInt();
                pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
                    ::GameCore::Combat::Member::PreviewTextType(6), szString);
            }
        }
    }

    const FixedPoint xInnerDefenseStrengthModifier(GetCity()->GetCombat().GetInnerDefenseStrengthModifier());
    xStrength += xInnerDefenseStrengthModifier;
    if (pkResults && xInnerDefenseStrengthModifier.AsInt() > 0) {
        Localization::String szString = Localization::Lookup("LOC_COMBAT_PREVIEW_DISTRICT_PALACE_BONUS");
        szString << xInnerDefenseStrengthModifier.AsInt();
        pkResults->AddPreviewText(::GameCore::Combat::MEMBER_DEFENDER,
            ::GameCore::Combat::Member::PreviewTextType(6), szString);
    }
    return xStrength;
}

// Linux XP2 RVA 0x29200f0
GameCore::FixedPoint Instance::GetDefenseStrength(bool bIgnoreDefensiveUnit) const {
    auto strength = GetBaseDefenseStrength();
    return strength + GetBaseDefenseStrengthModifiers(nullptr, bIgnoreDefensiveUnit);
}

// Linux XP2 RVA 0x2920150
GameCore::FixedPoint Instance::GetAttackStrength(bool bIgnoreDamage) const {
    const bool canAttack = HasWalls() || bIgnoreDamage;
    FixedPoint strength = canAttack
        ? FixedPoint(Context::Globals::GetPlayer(GetOwner()).GetStats().GetMaxRangedStrengthTrained())
        : FixedPoint(0);
    if (canAttack) strength += FixedPoint(GetCity()->GetCombat().GetRangedStrikeStrengthModifier());
    return strength;
}

// Linux XP2 RVA 0x29201f0
void Instance::ChangeRemainingAttackCount(int iDelta) {
    m_iRemainingAttacks = static_cast<int>(unsigned(m_iRemainingAttacks.get()) + iDelta);
    if (m_iRemainingAttacks.get() < 0) m_iRemainingAttacks = 0;
}

// Linux XP2 RVA 0x2920480
void Instance::SetSiegeStatus(bool bIsUnderSiege) {
    if (m_bUnderSiege.get() == bIsUnderSiege) return;
    m_bUnderSiege = bIsUnderSiege;
    Reporting::Event::Send(Reporting::Event::Type(0xfbada2c8), GetCity()->GetComponentID(), int(m_bUnderSiege.get()));
}

// Linux XP2 RVA 0x29205b0
int Instance::GetAttackRange() const {
    if (!(GetAttackStrength(false) > FixedPoint(0))) return 0;
    const auto* def = Definitions::GetDistrict_XP2Definitions().Find(GetTypeHash());
    if (!def) return 0;
    const unsigned range = def->GetAttackRange();
    return static_cast<int>(range + GetCity()->GetCombat().GetAttackRangeModifier());
}

} // namespace GameCore::District
