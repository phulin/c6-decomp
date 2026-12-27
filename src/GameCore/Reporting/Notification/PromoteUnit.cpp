#include "GameCore/Reporting/Notification/PromoteUnit.hpp"
#include "GameCore/Player/ComponentIDFromPointer.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/PoolType.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Localization/Functions.hpp"
#include "au/GameCore/Reporting/Notification/PromoteUnit.cpp.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d317b0
PromoteUnit::PromoteUnit() : Instance(Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE) {}

// Linux XP2 RVA 0x2d31850
bool PromoteUnit::IsDuplicate(const Instance& kCompareTo) const {
    return Instance::IsDuplicate(kCompareTo) && GetCount() == kCompareTo.GetCount();
}

// Linux XP2 RVA 0x2d318b0
bool PromoteUnit::IsValidForPhase() const {
    return Phase::Processor::IsAllowTacticalCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d31800
void PromoteUnit::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = false;
    m_iExpireOnTurnDelta = 0;
    m_aPromotableUnits.clear();
    m_aPromotableUnits.reserve(8);
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
}

// Linux XP2 RVA 0x2d31c70
void PromoteUnit::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE, &Create);
}

// Linux XP2 RVA 0x2d31ca0
void PromoteUnit::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d31b70
Instance* PromoteUnit::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    auto* entry = Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.cpp",
            132, 51, 0) PromoteUnit();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
    if (bIsAuto) {
        const auto& units = Context::Globals::GetPlayer(ePlayer).GetUnits();
        for (auto it = units.Begin(); it != units.End(); ++it) {
            const auto& unit = *it;
            if (unit.GetExperience().CanPromote())
                static_cast<PromoteUnit*>(entry)->AddPromotableUnit(unit.GetComponentID());
        }
    }
    return entry;
}

// Linux XP2 RVA 0x2d31890
bool PromoteUnit::IsExpired() const {
    return m_aPromotableUnits.size() == 0;
}

// Linux XP2 RVA 0x2d318c0
void PromoteUnit::AddPromotableUnit(const Player::ComponentID& unitID) {
    if (unitID != Player::ComponentID(nullptr)) {
        bool found = false;
        for (size_t i = 0; i < m_aPromotableUnits.size(); ++i)
            if (m_aPromotableUnits[i] == unitID) found = true;
        if (!found) {
            m_aPromotableUnits.push_back(unitID);
            if (GetTarget().IsInvalid()) {
                SetTarget(unitID);
                Localization::String unitName(Unit::CManager::GetUnit(unitID)->GetName());
                Localization::String summary = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_PROMOTION_AVAILABLE_SUMMARY");
                summary << unitName;
                Localization::String localizedSummary(summary.toUTF8());
                SetSummary(localizedSummary);
            }
        }
    }
}

// Linux XP2 RVA 0x2d31aa0
void PromoteUnit::RemovePromotableUnit(const Player::ComponentID& unitID) {
    if (!(unitID != Player::ComponentID(nullptr))) return;
    for (auto it = m_aPromotableUnits.begin(); it != m_aPromotableUnits.end();) {
        if (*it == unitID) {
            it = m_aPromotableUnits.erase(it);
            if (GetTarget() == unitID && m_aPromotableUnits.size()) SetTarget(m_aPromotableUnits[0]);
        } else {
            ++it;
        }
    }
}

} // namespace GameCore::Reporting::Notification
