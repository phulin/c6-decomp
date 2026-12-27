#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore::Notifications::Parameters {

enum class Types : uint { AutoActivate = static_cast<uint>(-153882949), AlwaysAutoActivate = static_cast<uint>(-1016948881), AutoActivateOptions = static_cast<uint>(-511692481), ScriptEventName = static_cast<uint>(-269833222), IsVisibleInUI = 2086716943, ShowIcon = static_cast<uint>(-1348530536), Icon = 978942234, AlwaysUnique = 1123843865, UniqueType = 1439147000, UserType = static_cast<uint>(-1944576561), GroupType = static_cast<uint>(-1625590584), SeverityLevel = 1838236326, BlocksTurnAdvancement = 1239339942, ExpireOnTurnDelta = static_cast<uint>(-465957646), ExpiresEndOfTurn = 2122592786, ExpiresEndOfNextTurn = static_cast<uint>(-1785342061), CanUserDismiss = static_cast<uint>(-1894402815), };

} // namespace GameCore::Notifications::Parameters
