#include "GameEffects/Effects/GrantPlot.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236c610
bool GameEffects::Effects::GrantPlot::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236c540
const char * GrantPlot::GetTypeName() { return "EFFECT_GRANT_PLOT"; }

// Linux XP2 RVA 0x236c550
void GrantPlot::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236c600
bool GrantPlot::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects
