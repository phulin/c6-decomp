#pragma once

#include "XP2/Types.hpp"

namespace GameCore::Reporting::Status {

bool Enable(bool enabled);
// XP2 declaration 0x2d4c310
bool IsEnabled();
// XP2 declaration 0x2d4c320
bool IsSuspended();
void Send(unsigned event, PlayerTypes player, Localization::String& message);

} // namespace GameCore::Reporting::Status
