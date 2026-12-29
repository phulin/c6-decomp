#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"

namespace GameCore::Reporting::Notification {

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
