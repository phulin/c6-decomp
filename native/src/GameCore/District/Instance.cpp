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
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/District/Instance.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Combat/Results.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/Validation.hpp"

namespace GameCore { extern int NUM_YIELD_TYPES; }

namespace GameCore::District {

// Linux XP2 RVA 0x2420e20
::Data::TypedVariantMap & Instance::EditDynamicProperties() { return m_kProperties.edit(); }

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
