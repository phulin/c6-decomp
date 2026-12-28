#pragma once
#include "GameCore/Reporting/Notification/Functions.hpp"
namespace GameCore::Reporting::Notification {
inline Notifications::Severity::Types GetSeverityTypeFromHash(uint hash) {
    using Severity = Notifications::Severity::Types;
    switch (hash) {
    case 0xfbd0c5d4: return Severity::LOW;
    case 0x28f649bb: return Severity::MEDIUM;
    case 0x386ff61e: return Severity::HIGH;
    case 0xba9f3062: return Severity::VERY_HIGH;
    case 0x6e897878: return Severity::CRITICAL;
    default: return hash < 5 ? Severity(hash) : Severity::NO_SEVERITY;
    }
}
}
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Reporting/Value.inl"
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
