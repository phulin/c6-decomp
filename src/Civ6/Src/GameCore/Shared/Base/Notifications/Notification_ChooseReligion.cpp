#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_ChooseReligion.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Reporting::Notification {

static PoolType ms_InstancePool;

// Linux XP2 RVA 0x2d2a1c0
bool ChooseReligion::IsValidForPhase() const {
    return Phase::Processor::IsAllowStrategicCommands(GetPlayerID());
}

// Linux XP2 RVA 0x2d2a0f0
void ChooseReligion::Initialize(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer* pkParameters) {
    Instance::Initialize(eType, ePlayer, bIsAuto, pkParameters);
    m_bCanUserDismiss = false;
    m_bBlocksTurnAdvancement = true;
    m_iExpireOnTurnDelta = 0;
    m_eDefaultEndTurnBlockingType = EndTurnBlockingTypes::ENDTURN_BLOCKING_RELIGION;
}

// Linux XP2 RVA 0x2d2a1f0
void ChooseReligion::Register() {
    Manager::Edit().Register(Notifications::Types::NOTIFICATION_CHOOSE_RELIGION, &Create);
}

// Linux XP2 RVA 0x2d2a220
void ChooseReligion::Unregister() {
    ms_InstancePool.Clear();
}

// Linux XP2 RVA 0x2d2a1d0
Instance* ChooseReligion::Create(Notifications::Types eType, PlayerTypes ePlayer, bool bIsAuto,
    const ::Data::TypedVariantKeyedContainer*) {
    return Instance::Create([](Notifications::Types) -> Instance* {
        return new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Notifications\Notification_ChooseReligion.cpp)", "Shared/Base/Notifications/Notification_ChooseReligion.cpp"),
            73, 51, 0) ChooseReligion();
    },
        &ms_InstancePool, eType, ePlayer, bIsAuto, nullptr);
}

// Linux XP2 RVA 0x2d2a120
bool ChooseReligion::IsExpired() const {
    const auto& player = GetPlayer();
    auto* religion = player.GetReligion().GetReligionCreated();
    if (player.IsHuman() && (religion == nullptr) && player.GetReligion().GetNumBeliefsEarned() > 0) {
        if (player.GetReligion().GetReligionTypeCreated() <= ReligionTypes::RELIGION_PANTHEON) return false;
        const int beliefs = player.GetReligion().GetReligionCreated()->m_Beliefs.size();
        if (beliefs < player.GetReligion().GetNumBeliefsEarned()) return false;
    }
    return true;
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

ChooseReligion::ChooseReligion() : Instance(Notifications::Types::NOTIFICATION_CHOOSE_RELIGION) {}

} // namespace GameCore::Reporting::Notification
