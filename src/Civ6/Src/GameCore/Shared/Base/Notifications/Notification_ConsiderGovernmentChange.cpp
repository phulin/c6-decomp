#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ConsiderGovernmentChange.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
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

// Linux XP2 RVA 0x2d2b570
bool ConsiderGovernmentChange::IsExpired() const {
    const auto& player = GetPlayer();
    const auto& culture = player.GetCulture();
    const bool starting = Player::Initializer::GetStartingGovernmentNotification(
        *Context::Globals::GetConfiguration(), player);
    if (player.GetCities().GetCount() > 0 && culture.CivicCompletedThisTurn() &&
        (culture.CivicUnlocksGovernment(culture.GetCivicCompletedThisTurn()) || starting) &&
        !culture.GovernmentChangeConsidered()) return false;
    return true;
}

// Linux XP2 RVA 0x2d2b5f0
bool ConsiderGovernmentChange::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2b600
bool ConsiderGovernmentChange::IsNeeded() const {
    return Instance::IsNeeded();
}

// Linux XP2 RVA 0x2d2b540
void ConsiderGovernmentChange::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_CONSIDER_GOVERNMENT_CHANGE;
}

// Linux XP2 RVA 0x2d2b630
void ConsiderGovernmentChange::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CONSIDER_GOVERNMENT_CHANGE, &Create);
}

// Linux XP2 RVA 0x2d2b660
void ConsiderGovernmentChange::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2b610
Instance* ConsiderGovernmentChange::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_ConsiderGovernmentChange.cpp)", "Shared/Base/Notifications/Notification_ConsiderGovernmentChange.cpp"),
            84, 51, 0) ConsiderGovernmentChange();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2b520
ConsiderGovernmentChange::ConsiderGovernmentChange() : Instance(Notifications::Types::NOTIFICATION_CONSIDER_GOVERNMENT_CHANGE) {}

} // namespace GameCore::Reporting::Notification
