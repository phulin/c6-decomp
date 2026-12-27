#pragma once

#include "Libraries.hpp"

namespace GameCore::Reporting::ConfigurationEvent { struct Type; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Reporting/ConfigurationEvent/ConfigurationValues.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

// XP2 declaration 0x2d48f70
bool Enable(bool bState);
// XP2 declaration 0x2d48f80
bool IsEnabled();
// XP2 declaration 0x2d48f90
bool IsSuspended();
// XP2 declaration 0x2d48fa0
int Send(GameCore::Reporting::ConfigurationEvent::Type kEvent);
// XP2 declaration 0x2d490c0
int Send(GameCore::Reporting::ConfigurationEvent::Type kEvent, GameCore::PlayerTypes ePlayer, GameCore::Reporting::ConfigurationEvent::ConfigurationValues & kConfig);
// XP2 declaration 0x2d49030
int Send(GameCore::Reporting::ConfigurationEvent::Type kEvent, GameCore::Reporting::ConfigurationEvent::ConfigurationValues & kConfig);

} // namespace GameCore::Reporting::ConfigurationEvent
