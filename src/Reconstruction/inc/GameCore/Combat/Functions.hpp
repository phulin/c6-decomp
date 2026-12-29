#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }

namespace GameCore::Combat {

// XP2 declaration 0x28c9640
void SendUnitDeathNotification(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Instance * pkKillerUnit, const GameCore::PlotCoord & kLocation, Localization::String & szDeathReportString);

} // namespace GameCore::Combat
