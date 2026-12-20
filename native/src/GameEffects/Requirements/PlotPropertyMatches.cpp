#include "GameEffects/Requirements/PlotPropertyMatches.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x238ecb0
void PlotPropertyMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x238ef40
// Linux XP2 RVA 0x238efc0
PlotPropertyMatches::~PlotPropertyMatches() {
    m_PlotPropertyChangedEventHandle.Unsubscribe();
    m_UnitMovedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x238eca0
const char* PlotPropertyMatches::GetTypeName() {
    return "REQUIREMENT_PLOT_PROPERTY_MATCHES";
}

} // namespace GameEffects::Requirements
