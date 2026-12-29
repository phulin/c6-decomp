#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PlayerDefeated.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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

// Linux XP2 RVA 0x2d31430
bool PlayerDefeated::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d313f0
void PlayerDefeated::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = true;
    m_bBlocksTurnAdvancement = false;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
}

// Linux XP2 RVA 0x2d31440
bool PlayerDefeated::IsDuplicate(const Instance& kCompareTo) const {
    if (int(m_kParameters.GetVariant(0xf06a2af2)) == int(kCompareTo.GetParameters().GetVariant(0xf06a2af2)) &&
        Instance::IsDuplicate(kCompareTo)) return true;
    return false;
}

// Linux XP2 RVA 0x2d31540
void PlayerDefeated::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_PLAYER_DEFEATED, &Create);
}

// Linux XP2 RVA 0x2d31570
void PlayerDefeated::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d31520
Instance* PlayerDefeated::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_PlayerDefeated.cpp)", "Shared/Base/Notifications/Notification_PlayerDefeated.cpp"),
            90, 51, 0) PlayerDefeated();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, pkParameters);
}

// Linux XP2 RVA 0x2d31420
bool PlayerDefeated::IsExpired() const {
    return m_bIsExpired;
}

// Linux XP2 RVA 0x2d314a0
void PlayerDefeated::Activate(bool) {
    if (m_bIsExpired) return;
    m_bIsExpired = true;
    if (bool(m_kParameters.GetVariant(0x2c48e22f)) == true) {
        const auto player = PlayerTypes(int(m_kParameters.GetVariant(0xf06a2af2)));
        if (player != PlayerTypes::NO_PLAYER)
            Diplomacy::Manager::RequestSession(player, Context::Globals::GetLocalPlayer(),
                Diplomacy::Statement::Types::Type(0x7ad627c), nullptr);
    }
    Dismiss();
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

PlayerDefeated::PlayerDefeated() : Instance(Notifications::Types::NOTIFICATION_PLAYER_DEFEATED) {}

} // namespace GameCore::Reporting::Notification
