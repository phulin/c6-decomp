#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityEntertainmentFromWonderAdjacentNextToLake.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2346700
const char * AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeName() { return "EFFECT_ADJUST_CITY_ENTERTAINMENT_FROM_WONDER_ADJACENT_TO_LAKE"; }

// Linux XP2 RVA 0x2346710
void AdjustCityEntertainmentFromWonderAdjacentNextToLake::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2346720
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& buildings = GameCore::Definitions::GetBuildingDefinitions();
    ArgumentProcessor args(parameters);
    m_eBuildingType = GameCore::BuildingTypes(args.GetDefinitionIndex("BuildingType", buildings, -1));
    return m_eBuildingType != GameCore::BuildingTypes(-1);
}

// Linux XP2 RVA 0x23467b0
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Apply(GameEffects::CityReference object) {
    int lakeCount = 0;
    const int buildingLocation = object->GetBuildings().GetBuildingLocation(m_eBuildingType);
    const auto * wonderPlot = GameCore::Context::Globals::GetMap()->GetPlot(buildingLocation);
    auto & editMap = *GameCore::Context::Globals::EditMap();
    if (wonderPlot) {
        if (wonderPlot->IsLake()) ++lakeCount;
        for (int direction = 0; direction < 6; ++direction) {
            const auto * adjacentPlot = editMap.GetAdjacentPlot(
                wonderPlot->GetX(), wonderPlot->GetY(), static_cast<GameCore::DirectionTypes>(direction));
            if (adjacentPlot && adjacentPlot->IsLake()) ++lakeCount;
        }
        object->EditGrowth().ChangeAmenitiesFromEntertainmentModified(lakeCount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2346880
bool AdjustCityEntertainmentFromWonderAdjacentNextToLake::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

// Linux XP2 RVA 0x2346890
bool GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake::SupportsRemove() const {
    return false;
}

namespace {

GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityEntertainmentFromWonderAdjacentNextToLake>> autoregAdjustCityEntertainmentFromWonderAdjacentNextToLake;

} // namespace
