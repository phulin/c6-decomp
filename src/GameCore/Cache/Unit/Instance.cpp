#include "auto/GameCore/Cache/Unit/Instance.inl"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/Unit/Functions.hpp"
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
#include "au/GameCore/Cache/Unit/Instance.cpp.h"

namespace GameCore::Cache::Unit {





































































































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

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x28057a0
void Instance::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects) {
    auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID());
    if (unit) {
        m_kVariants.m_bHasPendingOperations = (m_kVariants.m_bHasPendingOperations & true) | (unit->IsReadyToAutomate() << true);
        m_kVariants.m_bHasPendingOperations = (m_kVariants.m_bHasPendingOperations & true) | (unit->IsReadyToSelect() << true);
        return;
    }
}

} // namespace GameCore::Cache::Unit
