#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Reporting::ConfigurationEvent { struct Type; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"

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
