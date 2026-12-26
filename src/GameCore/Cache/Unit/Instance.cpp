#include "Types/VectorLifetime.inl"
#include "FixedPointT.inl"
#include "GameCore/Cache/Unit/Instance.hpp"
#include "GameCore/Cache/Game/EventStream/GamePauseEntry.hpp"
#include "GameCore/Cache/Unit/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitAbility/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitArchaeology/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitExperience/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitGreatPerson/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitRockBand/EventStream/Entry.hpp"
#include "GameCore/Cache/UnitTrade/EventStream/Entry.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/ObjectPairing/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Units.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Types/Vector.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/Unit/InstanceID.inl"
#include "GameCore/Cache/Unit/InstanceOwner.inl"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2728790
bool Instance::IsDelayedDeath() const {
    return m_kVariants.m_bDelayedDeath;
}

// Linux XP2 RVA 0x27287a0
GameCore::DomainTypes Instance::GetDomain() const {
    return m_kVariants.m_eDomain;
}

// Linux XP2 RVA 0x2728800
GameCore::Player::UnitID Instance::GetComponentID() const {
    return {m_kVariants.m_eOwner, m_kConstants.m_id};
}

// Linux XP2 RVA 0x27ae420
const GameCore::Cache::Unit::Archaeology & Instance::GetArchaeology() const {
    return m_kArchaeology;
}

// Linux XP2 RVA 0x27ae6a0
const GameCore::Cache::Unit::Experience & Instance::GetExperience() const {
    return m_kExperience;
}

// Linux XP2 RVA 0x27ae920
const GameCore::Cache::Unit::Ability & Instance::GetAbility() const {
    return m_kAbility;
}

// Linux XP2 RVA 0x27aeba0
const GameCore::Cache::Unit::GreatPerson & Instance::GetGreatPerson() const {
    return m_kGreatPerson;
}

// Linux XP2 RVA 0x27aee20
const GameCore::Cache::Unit::Trade & Instance::GetTrade() const {
    return m_kTrade;
}

// Linux XP2 RVA 0x27aee30
const ::Data::TypedVariantMap & Instance::GetProperties() const {
    return m_kProperties;
}

// Linux XP2 RVA 0x27af0a0
GameCore::UnitTypes Instance::GetUnitType() const {
    return m_kConstants.m_eTypeIndex;
}

// Linux XP2 RVA 0x27af0c0
GameCore::PlayerTypes Instance::GetOriginalOwner() const {
    return m_kConstants.m_eOriginalOwner;
}

// Linux XP2 RVA 0x27af120
bool Instance::IsAutomated() const {
    return static_cast<int>(m_kVariants.m_eAutomation) != -1;
}

// Linux XP2 RVA 0x27af130
bool Instance::IsDead() const {
    return GetDamage() >= GetMaxDamage();
}

// Linux XP2 RVA 0x27af160
int Instance::GetDamage() const {
    return m_kVariants.m_iDamage;
}

// Linux XP2 RVA 0x27af170
int Instance::GetMaxDamage() const {
    return m_kVariants.m_iMaxDamage;
}

// Linux XP2 RVA 0x27af180
bool Instance::IsReadyToAutomate() const {
    return m_kVariants.m_bIsReadyToAutomate;
}

// Linux XP2 RVA 0x27af190
bool Instance::IsReadyToSelect() const {
    return m_kVariants.m_bIsReadyToSelect;
}

// Linux XP2 RVA 0x27af1a0
bool Instance::IsReadyToMove() const {
    return m_kVariants.m_bIsReadyToMove;
}

// Linux XP2 RVA 0x27af1b0
bool Instance::IsCannotAttack() const {
    return m_kVariants.m_bCannotAttack;
}

// Linux XP2 RVA 0x27af1c0
bool Instance::IsEmbarked() const {
    return m_kVariants.m_bEmbarked;
}

// Linux XP2 RVA 0x27af1d0
bool Instance::HasPendingOperations() const {
    return m_kVariants.m_bHasPendingOperations;
}

// Linux XP2 RVA 0x27af1e0
bool Instance::HasMovedIntoZOC() const {
    return m_kVariants.m_bHasMovedIntoZOC;
}

// Linux XP2 RVA 0x27af1f0
bool Instance::HasHiddenVisibility() const {
    return m_kVariants.m_bHasHiddenVisibility;
}

// Linux XP2 RVA 0x27af200
bool Instance::IgnoresZOC() const {
    return m_kVariants.m_bIgnoresZOC;
}

// Linux XP2 RVA 0x27af210
int Instance::GetCombat() const {
    return m_kVariants.m_iCombat;
}

// Linux XP2 RVA 0x27af220
int Instance::GetRangedCombat() const {
    return m_kVariants.m_iRangedCombat;
}

// Linux XP2 RVA 0x27af230
int Instance::GetBombardCombat() const {
    return m_kVariants.m_iBombardCombat;
}

// Linux XP2 RVA 0x27af240
int Instance::GetAntiAirCombat() const {
    return m_kVariants.m_iAntiAirCombat;
}

// Linux XP2 RVA 0x27af250
int Instance::GetRange() const {
    return m_kVariants.m_iRange;
}

// Linux XP2 RVA 0x27af260
int Instance::GetMaxMoves() const {
    return m_kVariants.m_iMaxMoves;
}

// Linux XP2 RVA 0x27af330
int Instance::GetAttacksRemaining() const {
    return m_kVariants.m_iAttacksRemaining;
}

// Linux XP2 RVA 0x27af340
int Instance::GetFormationMaxMoves() const {
    return m_kVariants.m_iFormationMaxMoves;
}

// Linux XP2 RVA 0x27af350
int Instance::GetBuildCharges() const {
    return m_kVariants.m_iBuildCharges;
}

// Linux XP2 RVA 0x27af360
int Instance::GetDisasterCharges() const {
    return m_kVariants.m_iDisasterCharges;
}

// Linux XP2 RVA 0x27af370
int Instance::GetParkCharges() const {
    return m_kVariants.m_iParkCharges;
}

// Linux XP2 RVA 0x27af380
int Instance::GetSpreadCharges() const {
    return m_kVariants.m_iSpreadCharges;
}

// Linux XP2 RVA 0x27af390
int Instance::GetReligiousHealCharges() const {
    return m_kVariants.m_iReligiousHealCharges;
}

// Linux XP2 RVA 0x27af3a0
int Instance::GetActionCharges() const {
    return m_kVariants.m_iActionCharges;
}

// Linux XP2 RVA 0x27af3b0
int Instance::GetReligiousStrength() const {
    return m_kVariants.m_iReligiousStrength;
}

// Linux XP2 RVA 0x27af410
GameCore::ReligionTypes Instance::GetReligionType() const {
    return m_kVariants.m_eReligionType;
}

// Linux XP2 RVA 0x27af420
int Instance::GetFortifyTurns() const {
    return m_kVariants.m_iFortifyTurns;
}

// Linux XP2 RVA 0x27af4d0
const char * Instance::GetName() const {
    return m_kVariants.m_szName.c_str();
}

// Linux XP2 RVA 0x27af530
GameCore::MilitaryFormationTypes Instance::GetMilitaryFormation() const {
    return m_kVariants.m_eMilitaryFormation;
}

// Linux XP2 RVA 0x27af5a0
GameCore::FormationClassTypes Instance::GetFormationClass() const {
    return m_kVariants.m_eFormationClass;
}

// Linux XP2 RVA 0x27af5c0
int Instance::GetUpgradeCost() const {
    return m_kVariants.m_iUpgradeCost;
}

// Linux XP2 RVA 0x27af5d0
int Instance::GetGreatWorkIndex() const {
    return m_kVariants.m_iGreatWorkIndex;
}

// Linux XP2 RVA 0x27af640
GameCore::UnitOperationTypes Instance::GetSpyOperation() const {
    return m_kVariants.m_eSpyOperation;
}

// Linux XP2 RVA 0x27af660
int Instance::GetSpyOperationEndTurn() const {
    return m_kVariants.m_iSpyOperationEndTurn;
}

// Linux XP2 RVA 0x27af670
int Instance::GetAirSlots() const {
    return m_kVariants.m_iAirSlots;
}

// Linux XP2 RVA 0x27af680
GameCore::PlayerTypes Instance::GetBarbarianTargetPlayer() const {
    return m_kVariants.m_eBarbarianTargetPlayer;
}

// Linux XP2 RVA 0x27b3a60
int Instance::GetActivityType() const {
    return static_cast<int>(m_kVariants.m_eActivity);
}

// Linux XP2 RVA 0x2805720
void Instance::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventData, bool) {
    m_kArchaeology.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805730
void Instance::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventData, bool) {
    m_kExperience.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805740
void Instance::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventData, bool) {
    m_kGreatPerson.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805750
void Instance::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventData, bool) {
    m_kRockBand.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805760
void Instance::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventData, bool) {
    m_kTrade.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805780
void Instance::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventData, bool) {
    m_kAbility.Update(kEventData, true);
}

// Linux XP2 RVA 0x28058d0
GameCore::HeroClassTypes Instance::GetHeroClassType() const {
    return m_kVariants.m_eHeroClass;
}

// Linux XP2 RVA 0x2814960
const GameCore::Cache::Unit::RockBand & Instance::GetRockBand() const {
    return m_kRockBand;
}

// Linux XP2 RVA 0x2814970
GameCore::ResourceTypes Instance::GetUpgradeResource() const {
    return m_kVariants.m_eUpgradeResourceType;
}

// Linux XP2 RVA 0x2814980
int Instance::GetUpgradeResourceCost() const {
    return m_kVariants.m_iUpgradeResourceCost;
}

// Linux XP2 RVA 0x2c93d70
GameCore::UnitTypes Instance::GetType() const {
    return m_kConstants.m_eTypeIndex;
}

// Linux XP2 RVA 0x2c93d80
bool Instance::IsCombat() const {
    return m_kVariants.m_iCombat > 0 || m_kVariants.m_iRangedCombat > 0 || m_kVariants.m_iBombardCombat > 0;
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27aef90
int Instance::GetX() const {
    return m_kVariants.m_kLocation.x;
}

// Linux XP2 RVA 0x27aefa0
int Instance::GetY() const {
    return m_kVariants.m_kLocation.y;
}

// Linux XP2 RVA 0x278a480
GameCore::PlotCoord Instance::GetLocation() const {
    return m_kVariants.m_kLocation;
}

// Linux XP2 RVA 0x27af2d0
GameCore::FixedPoint Instance::GetMovesRemaining() const {
    return m_kVariants.m_xMovesRemaining;
}

// Linux XP2 RVA 0x27af2f0
GameCore::FixedPoint Instance::GetMovementMovesRemaining() const {
    return m_kVariants.m_xMovementMovesRemaining;
}

// Linux XP2 RVA 0x27af310
GameCore::FixedPoint Instance::GetFormationMovesRemaining() const {
    return m_kVariants.m_xFormationMovesRemaining;
}

// Linux XP2 RVA 0x27af5e0
GameCore::Player::ComponentID::IDType Instance::GetArchaeologyHomeCity() const {
    return m_kVariants.m_idArchaeologyHomeCity;
}

// Linux XP2 RVA 0x28056c0
void Instance::Update(const GameCore::Cache::Unit::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kConstants = kEventData.m_kConstants;
    m_kVariants = kEventData.m_kVariants;
    m_kProperties.Copy(kEventData.m_kProperties, nullptr, false);
}

} // namespace GameCore::Cache::Unit

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2804f10
Instance::Instance()
    : m_kArchaeology(this), m_kExperience(this), m_kGreatPerson(this),
      m_kRockBand(this), m_kTrade(this), m_kAbility(this) {}

// Linux XP2 RVA 0x2805820
bool Instance::IsHuman() const {
    return GetOwner() != PlayerTypes::NO_PLAYER && Context::GetPlayer(GetOwner()).IsHuman();
}

// Linux XP2 RVA 0x2805850
int Instance::GetFormationUnitCount() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetFormationUnitCount();
    return -1;
}

// Linux XP2 RVA 0x2805890
int Instance::GetFormationID() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetFormationID();
    return -1;
}

// Linux XP2 RVA 0x28058e0
Localization::String Instance::GetLootName() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetEspionage().GetLootName();
    return "";
}

// Linux XP2 RVA 0x2805930
Localization::String Instance::GetPursuingSpyName() const {
    if (const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID())) return unit->GetEspionage().GetPursuingSpyName();
    return "";
}

// Linux XP2 RVA 0x2805980
int Instance::GetBarbarianTribeIndex() const {
    int tribe = -1;
    const auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID());
    if (unit && unit->IsBarbarian()) tribe = unit->GetBarbarianTribeIndex();
    return tribe;
}

// Linux XP2 RVA 0x28059d0
bool Instance::GetAirUnits(eastl::vector<const Instance*, eastl::allocator>* pkUnitList) const {
    const auto& children = ObjectPairing::Manager::GetInstance().GetChildren(GetComponentID());
    for (auto child = children.begin(); child != children.end(); ++child) {
        if (child->GetType() != 1) continue;
        const auto* unit = Context::GetPlayer(GetOwner()).GetUnits().Find(child->GetID());
        if (unit && unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) pkUnitList->push_back(unit);
    }
    return pkUnitList->size() != 0;
}

} // namespace GameCore::Cache::Unit
