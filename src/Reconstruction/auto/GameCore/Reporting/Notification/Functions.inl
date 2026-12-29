#pragma once
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
namespace GameCore::Reporting::Notification {
inline Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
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
}
namespace GameCore::Reporting::Notification {
inline Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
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
}
