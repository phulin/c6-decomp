#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Data { class TypedVariantVectorMap; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Reporting::Notification { struct Type; }
namespace GameCore::Reporting { class Value; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::Notification {

// XP2 declaration 0x2d2d640
GameCore::Notifications::Severity::Types GetSeverityTypeFromHash(uint hSeverityType);
// XP2 declaration 0x2d4b390
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent);
// XP2 declaration 0x2d4c1e0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const ::Data::TypedVariantVectorMap & kValues);
// XP2 declaration 0x2d4b7c0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Reporting::Value & kValue);
// XP2 declaration 0x2d4b8a0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1);
// XP2 declaration 0x2d4b9b0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2);
// XP2 declaration 0x2d4baf0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2, const GameCore::Reporting::Value & kValue3);
// XP2 declaration 0x2d4b3e0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Player::ComponentID & kID);
// XP2 declaration 0x2d4b470
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kLocation);
// XP2 declaration 0x2d4b5c0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Player::ComponentID & kID, const GameCore::PlotCoord & kLocation, Localization::String & szMessage, Localization::String & szSummary);
// XP2 declaration 0x2d4b510
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::Player::ComponentID & kID, Localization::String & szMessage, Localization::String & szSummary);
// XP2 declaration 0x2d4b680
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::PlotCoord & kLocation);
// XP2 declaration 0x2d4b710
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, const GameCore::PlotCoord & kLocation, Localization::String & szMessage, Localization::String & szSummary);
// XP2 declaration 0x2d4c260
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, Localization::String & szMessage, Localization::String & szSummary, const ::Data::TypedVariantVectorMap & kValues);
// XP2 declaration 0x2d4bc60
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, Localization::String & szMessage, Localization::String & szSummary, const GameCore::Reporting::Value & kValue);
// XP2 declaration 0x2d4bd80
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, Localization::String & szMessage, Localization::String & szSummary, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1);
// XP2 declaration 0x2d4bed0
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, Localization::String & szMessage, Localization::String & szSummary, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2);
// XP2 declaration 0x2d4c040
GameCore::Player::ComponentID Send(GameCore::PlayerTypes eToPlayer, GameCore::Reporting::Notification::Type kEvent, Localization::String & szMessage, Localization::String & szSummary, const GameCore::Reporting::Value & kValue0, const GameCore::Reporting::Value & kValue1, const GameCore::Reporting::Value & kValue2, const GameCore::Reporting::Value & kValue3);

} // namespace GameCore::Reporting::Notification

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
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
