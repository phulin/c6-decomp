#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Unit/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Trade_EventStream.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "au/GameCore/Cache/Unit/Instance.cpp.h"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x2805750
void Instance::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEventData, bool) {
    m_kRockBand.Update(kEventData, true);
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

// Linux XP2 RVA 0x2805740
void Instance::Update(const GameCore::Cache::UnitGreatPerson::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kGreatPerson.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805730
void Instance::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kExperience.Update(kEventData, true);
}

// Linux XP2 RVA 0x28057a0
void Instance::Update(const GameCore::Cache::Game::EventStream::GamePauseEntry & kEventEntry, bool bUpdateChildObjects) {
    auto* unit = GameCore::Unit::CManager::GetUnit(GetComponentID());
    if (unit) {
        m_kVariants.m_bHasPendingOperations = (m_kVariants.m_bHasPendingOperations & true) | (unit->IsReadyToAutomate() << true);
        m_kVariants.m_bHasPendingOperations = (m_kVariants.m_bHasPendingOperations & true) | (unit->IsReadyToSelect() << true);
    }
}

// Linux XP2 RVA 0x2805720
void Instance::Update(const GameCore::Cache::UnitArchaeology::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kArchaeology.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805760
void Instance::Update(const GameCore::Cache::UnitTrade::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kTrade.Update(kEventData, true);
}

// Linux XP2 RVA 0x2805780
void Instance::Update(const GameCore::Cache::UnitAbility::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    m_kAbility.Update(kEventData, true);
}

} // namespace GameCore::Cache::Unit
