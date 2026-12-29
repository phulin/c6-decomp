#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Reporting::Notification {

struct Type {
    uint m_hType;
    uint m_hSubType;
    // XP2 declaration 0x242b880
    Type(uint hType);
    Type(uint, uint);
};

// Linux XP2 RVA 0x242b880
inline Type::Type(uint hType)
    : m_hType(hType), m_hSubType(0) {}

} // namespace GameCore::Reporting::Notification

namespace Data { class TypedVariantVectorMap; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Reporting::Notification { struct Type; }
namespace GameCore::Reporting { class Value; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Reporting::Notification {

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
