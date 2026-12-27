#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Instance.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Reporting/Value.inl"

namespace GameCore::Reporting::Notification {

// Linux XP2 RVA 0x2d2d640
Notifications::Severity::Types GetSeverityTypeFromHash(uint hash) {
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

// Linux XP2 RVA 0x2d4b390
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent) {
    return Manager::Edit().Send(eToPlayer, Notifications::Types(kEvent.m_hType), kEvent.m_hSubType);
}

// Linux XP2 RVA 0x2d4c1e0
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const ::Data::TypedVariantVectorMap& kValues) {
    if (!Manager::Edit().AcceptsNotifications(eToPlayer)) return {};
    auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, &kValues);
    if (!entry) return {};
    return Manager::Edit().Send(eToPlayer, entry);
}

// Linux XP2 RVA 0x2d4b8a0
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

// Linux XP2 RVA 0x2d4b9b0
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

// Linux XP2 RVA 0x2d4b3e0
Player::ComponentID Send(PlayerTypes eToPlayer, Type kEvent,
    const Player::ComponentID& kID) {
    if (!Manager::Edit().AcceptsNotifications(eToPlayer)) return {};
    auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
    if (!entry) return {};
    entry->SetTarget(kID);
    return Manager::Edit().Send(eToPlayer, entry);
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
    if (!Manager::Edit().AcceptsNotifications(eToPlayer)) return {};
    auto* entry = Manager::Edit().Create(Notifications::Types(kEvent.m_hType), eToPlayer, false, nullptr);
    if (!entry) return {};
    entry->SetLocation(kLocation);
    return Manager::Edit().Send(eToPlayer, entry);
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
