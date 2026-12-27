#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustCityEntertainmentFromWonderAdjacentNextToLake.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Instance.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustCityEntertainmentFromWonderAdjacentNextToLake.cpp.h"

// Linux XP2 RVA 0x2346890
bool GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346700
const char * AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() { return "EFFECT_ADJUST_CITY_ENTERTAINMENT_FROM_WONDER_ADJACENT_TO_LAKE"; }

// Linux XP2 RVA 0x2346710
void AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346720
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_eBuildingType = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return m_eBuildingType != GameCore::BuildingTypes(-1);
}

// Linux XP2 RVA 0x2346880
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Remove(GameEffects::CityReference object) { return false; }

// Linux XP2 RVA 0x23467b0
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Apply(GameEffects::CityReference object) {
    const int buildingLocation = object->GetBuildings().GetBuildingLocation(m_eBuildingType);
    const auto * map = GameCore::Context::Globals::GetMap();
    const auto * wonderPlot = map->GetPlot(buildingLocation);
    auto & editMap = *GameCore::Context::Globals::EditMap();
    if (!wonderPlot) return false;

    int lakeCount = wonderPlot->IsLake();
    for (int direction = 0; direction < 6; ++direction) {
        const auto * adjacentPlot = editMap.GetAdjacentPlot(
            wonderPlot->GetX(), wonderPlot->GetY(), static_cast<GameCore::DirectionTypes>(direction));
        if (adjacentPlot) lakeCount += adjacentPlot->IsLake();
    }
    object->EditGrowth().ChangeAmenitiesFromEntertainmentModified(lakeCount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustCityEntertainmentFromWonderAdjacentNextToLake.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>> autoregAdjustCityEntertainmentFromWonderAdjacentNextToLake;
}
