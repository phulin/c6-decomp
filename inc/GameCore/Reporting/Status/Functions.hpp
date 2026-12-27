#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace Localization { class String; }

#include "GameCore/GossipTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/Status/StatusTypes.hpp"
#include "uint.hpp"

namespace GameCore::Reporting::Status {

// XP2 declaration 0x2d4c300
bool Enable(bool bState);
// XP2 declaration 0x2d4c310
bool IsEnabled();
// XP2 declaration 0x2d4c320
bool IsSuspended();
// XP2 declaration 0x2d4c590
void Send(GameCore::Reporting::Status::StatusTypes eType, uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, GameCore::GossipTypes eSubType, Localization::String & szMessage);
// XP2 declaration 0x2d4c660
void Send(GameCore::Reporting::Status::StatusTypes eType, uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, const GameCore::Player::ComponentID & kID, Localization::String & szMessage);
// XP2 declaration 0x2d4c4d0
void Send(GameCore::Reporting::Status::StatusTypes eType, uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, Localization::String & szMessage);
// XP2 declaration 0x2d4c3e0
void Send(uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, const GameCore::Player::ComponentID & kID, Localization::String & szMessage);
// XP2 declaration 0x2d4c330
void Send(uint uiParentEventID, GameCore::PlayerTypes ePerspectivePlayer, Localization::String & szMessage);

} // namespace GameCore::Reporting::Status
