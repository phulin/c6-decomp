#include "GameEffects/Collections/SinglePlotYields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/PlotYields.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342390
const char * SinglePlotYields::GetTypeName() { return "COLLECTION_SINGLE_PLOT_YIELDS"; }

// Linux XP2 RVA 0x23423a0
void SinglePlotYields::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
