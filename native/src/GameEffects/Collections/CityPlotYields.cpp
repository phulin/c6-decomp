#include "GameEffects/Collections/CityPlotYields.hpp"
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

// Linux XP2 RVA 0x233f830
const char * CityPlotYields::GetTypeName() { return "COLLECTION_CITY_PLOT_YIELDS"; }

// Linux XP2 RVA 0x233f840
void CityPlotYields::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
