#include "GameCore/Rules/Cities/Shared/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Properties/Types.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Utilities/Functions.hpp"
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

}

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
