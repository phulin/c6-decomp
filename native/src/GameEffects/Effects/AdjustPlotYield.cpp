#include "GameEffects/Effects/AdjustPlotYield.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2352ed0
const char * AdjustPlotYield::GetTypeName() { return "EFFECT_ADJUST_PLOT_YIELD"; }

// Linux XP2 RVA 0x2352ee0
void AdjustPlotYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("AdjustPlotYield");
    info.Description("Adjusts the yield of a given plot by the specified values.");
    info.Argument("YieldType")
        .Description("One or more yield types separated by a comma.")
        .ArgumentType("database")
        .DatabaseKind("KIND_YIELD")
        .IsRequired();
    info.Argument("Amount")
        .Description("The amount of yield change.  Must be either a single value or multiple to match each yield type.")
        .ArgumentType("int")
        .IsRequired();
}

} // namespace GameEffects::Effects
