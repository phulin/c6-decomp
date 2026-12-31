#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d4b390
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent) {
    return Manager::Edit().Send(eToPlayer, Notifications::Types(kEvent.m_hType), kEvent.m_hSubType);
}

// Linux XP2 RVA 0x2d4c1e0
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const ::Data::TypedVariantVectorMap& kValues) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &kValues);
        if (entry) {
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4b3e0
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const Player::ComponentID& kID) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
        if (entry) {
            entry->SetTarget(kID);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4b5c0
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const Player::ComponentID& kID,
    const PlotCoord& kLocation,
    Localization::String& szMessage, Localization::String& szSummary) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
        if (entry) {
            entry->SetTarget(kID);
            entry->SetLocation(kLocation);
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4b510
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const Player::ComponentID& kID,
    Localization::String& szMessage, Localization::String& szSummary) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
        if (entry) {
            entry->SetTarget(kID);
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4b680
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const PlotCoord& kLocation) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
        if (entry) {
            entry->SetLocation(kLocation);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4b710
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const PlotCoord& kLocation,
    Localization::String& szMessage, Localization::String& szSummary) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
        if (entry) {
            entry->SetLocation(kLocation);
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4c260
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    Localization::String& szMessage, Localization::String& szSummary,
    const ::Data::TypedVariantVectorMap& kValues) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &kValues);
        if (entry) {
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4bc60
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    Localization::String& szMessage, Localization::String& szSummary,
    const Value& kValue) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        ParameterMap parameters;
        parameters.SetVariant(kValue.GetKey(), kValue.GetValue());
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &parameters);
        if (entry) {
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4bd80
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    Localization::String& szMessage, Localization::String& szSummary,
    const Value& kValue0,
    const Value& kValue1) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        ParameterMap parameters;
        parameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
        parameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &parameters);
        if (entry) {
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

// Linux XP2 RVA 0x2d4c040
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    Localization::String& szMessage, Localization::String& szSummary,
    const Value& kValue0,
    const Value& kValue1,
    const Value& kValue2,
    const Value& kValue3) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        ParameterMap parameters;
        parameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
        parameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
        parameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
        parameters.SetVariant(kValue3.GetKey(), kValue3.GetValue());
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &parameters);
        if (entry) {
            entry->SetMessage(szMessage);
            entry->SetSummary(szSummary);
            return Manager::Edit().Send(eToPlayer, entry);
        }
    }
    return {};
}

} // namespace GameCore::Reporting::Notification

namespace GameCore::Reporting::Notification {

Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const Value& kValue0,
    const Value& kValue1) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        ParameterMap parameters;
        parameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
        parameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &parameters);
        if (entry) return Manager::Edit().Send(eToPlayer, entry);
    }
    return {};
}

Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const Value& kValue0,
    const Value& kValue1,
    const Value& kValue2) {
    if (Manager::Edit().AcceptsNotifications(eToPlayer)) {
        ParameterMap parameters;
        parameters.SetVariant(kValue0.GetKey(), kValue0.GetValue());
        parameters.SetVariant(kValue1.GetKey(), kValue1.GetValue());
        parameters.SetVariant(kValue2.GetKey(), kValue2.GetValue());
        auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &parameters);
        if (entry) return Manager::Edit().Send(eToPlayer, entry);
    }
    return {};
}

} // namespace GameCore::Reporting::Notification
