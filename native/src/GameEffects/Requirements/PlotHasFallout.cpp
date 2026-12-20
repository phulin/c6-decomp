#include "GameEffects/Requirements/PlotHasFallout.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238d650
const char * PlotHasFallout::GetTypeName() { return "REQUIREMENT_PLOT_HAS_FALLOUT"; }

// Linux XP2 RVA 0x238d660
void PlotHasFallout::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
