#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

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
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_PromoteUnit.cpp)", "Shared/Base/Notifications/Notification_PromoteUnit.cpp"),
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
    return m_aPromotableUnits.size() <= 0;
}

// Linux XP2 RVA 0x2d318c0
void PromoteUnit::AddPromotableUnit(const Player::ComponentID& unitID) {
    if (unitID != Player::ComponentID(nullptr)) {
        bool found = false;
        for (int i = 0; i < m_aPromotableUnits.size(); ++i)
            if (m_aPromotableUnits[i] == unitID) found = true;
        if (!found) {
            m_aPromotableUnits.push_back(unitID);
            if (GetTarget().IsInvalid()) {
                SetTarget(unitID);
                Localization::String unitName(Unit::CManager::GetUnit(unitID)->GetName());
                Localization::String summary = Localization::Lookup(
                    "LOC_NOTIFICATION_UNIT_PROMOTION_AVAILABLE_SUMMARY");
                summary << unitName;
                SetSummary(summary.toUTF8());
            }
        }
    }
}

// Linux XP2 RVA 0x2d31aa0
void PromoteUnit::RemovePromotableUnit(const Player::ComponentID& unitID) {
    if (unitID != Player::ComponentID(nullptr)) {
        for (auto it = m_aPromotableUnits.begin(); it != m_aPromotableUnits.end();) {
            if (*it == unitID) {
                it = m_aPromotableUnits.erase(it);
                if (GetTarget() == unitID) {
                    if (m_aPromotableUnits.size() > 0) {
                        SetTarget(m_aPromotableUnits[0]);
                    }
                }
            } else {
                ++it;
            }
        }
    }
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

PromoteUnit::PromoteUnit() : Instance(Notifications::Types::NOTIFICATION_UNIT_PROMOTION_AVAILABLE) {}

} // namespace GameCore::Reporting::Notification
