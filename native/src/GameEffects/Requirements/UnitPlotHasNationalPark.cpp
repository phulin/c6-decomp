#include "GameEffects/Requirements/UnitPlotHasNationalPark.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f4530
void UnitPlotHasNationalPark::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Requirements
