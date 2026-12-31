#include <EASTL/vector.h>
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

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

Instance::Instance() = default;

void Instance::TransferCityProperties(const ::Data::TypedVariantMap properties,
                                      GameCore::City::Instance * city) const {
    constexpr uint key = 0x64a77ab9;
    if (const auto * value = properties.FindVariant(key))
        city->EditDynamicProperties().SetVariant(key, *value);
}

// Linux XP2 RVA 0x26ac3c0
void Instance::OnCityBuildingOverrideAdded(GameCore::City::Instance & city,
                                           GameCore::BuildingTypes oldBuilding,
                                           GameCore::BuildingTypes newBuilding) const {
    const auto & manager = GameCore::Game::HeroesManager::Get();
    if (manager.IsActive()) manager.OnCityBuildingOverrideAdded(city, oldBuilding, newBuilding);
}

} // namespace GameCore::Rules::Cities::Shared

// Linux XP2 RVA 0x26ac410
void GameCore::Rules::Cities::Shared::Instance::OnCityBuildingOverrideRemoved(GameCore::City::Instance &, GameCore::BuildingTypes, GameCore::BuildingTypes) const {}

namespace GameCore::Rules::Cities::Shared {

// Linux XP2 RVA 0x26ac420
void Instance::RelocateBuildingGreatWorks(
    GameCore::City::Instance & city,
    const eastl::vector<GameCore::GreatWorkListIndex, eastl::allocator> & works) const {
    if (works.size() == 0) return;
    const auto & buildings = city.GetBuildings();
    auto work = works.begin();
    const auto worksEnd = works.end();
    if (work == worksEnd) return;
    do {
        const auto index = *work;
        if (buildings.CanAddGreatWork(index, nullptr)) {
            city.EditBuildings().AddGreatWork(index);
        } else {
            auto & cities = GameCore::Context::Globals::EditPlayer(city.GetOwner()).EditCities();
            auto target = cities.begin();
            const auto citiesEnd = cities.end();
            for (; target != citiesEnd; ++target) {
                auto & targetCity = *target;
                if (targetCity.GetID() == city.GetID()) continue;
                if (targetCity.GetBuildings().CanAddGreatWork(index, nullptr))
                    targetCity.EditBuildings().AddGreatWork(index);
            }
        }
        ++work;
    } while (work != worksEnd);
}

// Linux XP2 RVA 0x26ac590
const GameCore::City::Instance * Instance::GetNearestPlayerCity(
    GameCore::PlayerTypes playerType, GameCore::PlotCoord location, int maxDistance) {
    const GameCore::City::Instance * pkNearestCity = nullptr;
    const GameCore::Player::Instance * pkPlayer = GameCore::Player::Manager::Get().GetValidPlayer(playerType);
    if (pkPlayer) {
        const GameCore::Map::Instance & kMap = GameCore::Map::Get();
        int iBestDistance = maxDistance + 1;
        const auto & playerCities = pkPlayer->GetCities();
        for (auto city = playerCities.Begin(); city != playerCities.End(); ++city) {
            const int iDistance = kMap.GetPlotDistance(city->GetLocation(), location);
            if (iDistance < iBestDistance) {
                iBestDistance = iDistance;
                pkNearestCity = GameCore::City::CManager::GetCity(city->GetComponentID());
            }
        }
    }
    return pkNearestCity;
}

} // namespace GameCore::Rules::Cities::Shared
