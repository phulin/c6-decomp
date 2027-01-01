#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_FillCivicSlot.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2c8f0
FillCivicSlot::FillCivicSlot() : Instance(Notifications::Types::NOTIFICATION_FILL_CIVIC_SLOT) {}

// Linux XP2 RVA 0x2d2c910
void FillCivicSlot::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_FILL_CIVIC_SLOT;
}

// Linux XP2 RVA 0x2d2c940
bool FillCivicSlot::IsExpired() const {
    const auto& kPlayer = GetPlayer();
    const auto& kCulture = kPlayer.GetCulture();

    const bool policiesEnabled = !Context::Globals::GetParameters()->POLICY_REQUIRE_CITIES() || kPlayer.GetCities().GetCount() > 0;
    const bool bCultureActive = !kCulture.IsInAnarchy();
    if (policiesEnabled && bCultureActive) {
        bool bSlotsNeedFilling = kCulture.GetNumPolicySlotsOpen() > 0;
        if (Context::Globals::GetParameters()->GOVERNMENT_ALLOW_EMPTY_POLICY_SLOTS()) {
            bSlotsNeedFilling = kCulture.GetNumPolicySlotsOpen() == kCulture.GetNumPolicySlots();
        }
        const bool bEnoughPoliciesToFill = kCulture.CanFillAllPolicySlots();
        if (bSlotsNeedFilling && bEnoughPoliciesToFill) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2d2c9e0
bool FillCivicSlot::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2c9f0
bool FillCivicSlot::IsNeeded() const {
    return Instance::IsNeeded();
}

// Linux XP2 RVA 0x2d2ca00
Instance* FillCivicSlot::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_FillCivicSlot.cpp)", "Shared/Base/Notifications/Notification_FillCivicSlot.cpp"),
            98, 51, 0) FillCivicSlot();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2ca20
void FillCivicSlot::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_FILL_CIVIC_SLOT, &Create);
}

// Linux XP2 RVA 0x2d2ca50
void FillCivicSlot::Unregister() {
    ms_InstancePool.Clear();
}

} // namespace GameCore::Reporting::Notification
