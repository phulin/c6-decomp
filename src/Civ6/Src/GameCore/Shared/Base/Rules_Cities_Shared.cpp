#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Rules/Cities/Shared/Instance.cpp.h"

namespace GameCore {
extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC;
}

namespace GameCore::Rules::Cities::Shared {

// Linux XP2 RVA 0x26ac220
const GameCore::Map::Plot::Instance * Instance::GetBestWonderLocation(
    const GameCore::City::Instance * city, GameCore::BuildingTypes wonder) {
    const auto & map = GameCore::Map::Get();
    const auto & builder = map.GetImprovementBuilder();
    for (uint index = 0; index < GameCore::City::CityHexspace::GetNumPlots(); ++index) {
        if (index == 0) continue;
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(city, index);
        if (plot && plot->GetCityAttributes().GetWonderType() == wonder) return plot;
    }
    for (uint index = 0; index < GameCore::City::CityHexspace::GetNumPlots(); ++index) {
        if (index == 0) continue;
        const auto * plot = GameCore::City::CityHexspace::GetPlotFromCityIndex(city, index);
        if (plot && builder.CanHaveWonder(plot, wonder, city->GetOwner(), false, false,
                                          false, false, false, city))
            return plot;
    }
    return nullptr;
}

// Linux XP2 RVA 0x26ac310
const bool Instance::IsGreatWorkReligious(GameCore::GreatWorkTypes type) {
    if (type == GameCore::GreatWorkTypes(-1)) return false;
    const auto * definition = GameCore::Definitions::GetGreatWorkDefinitions().At(
        static_cast<uint>(type));
    if (!definition) return false;
    if (definition->GetProperty(static_cast<uint>(
            GameCore::Definition::Properties::Types::GREATWORKOBJECT_IS_RELIGIOUS)))
        return true;
    return definition->GetGreatWorkObjectReference()->GetCollectionIndex() ==
           static_cast<uint>(GameCore::GREATWORKOBJECT_RELIC);
}

} // namespace GameCore::Rules::Cities::Shared

namespace GameCore::Rules::Cities::Shared {

Instance::Instance() = default;

} // namespace GameCore::Rules::Cities::Shared

namespace GameCore::Rules::Cities::Shared {

void Instance::TransferCityProperties(const ::Data::TypedVariantMap properties,
                                      GameCore::City::Instance * city) const {
    constexpr uint key = 0x64a77ab9;
    if (const auto * value = properties.FindVariant(key))
        city->EditDynamicProperties().SetVariant(key, *value);
}

} // namespace GameCore::Rules::Cities::Shared
