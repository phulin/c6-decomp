#include "GameEffects/Collections/PlayerPlotYields.hpp"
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

// Linux XP2 RVA 0x2341dd0
const char * PlayerPlotYields::GetTypeName() { return "COLLECTION_PLAYER_PLOT_YIELDS"; }

// Linux XP2 RVA 0x2341de0
void PlayerPlotYields::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Collections
