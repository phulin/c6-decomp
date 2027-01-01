#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"

#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_City.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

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

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICity.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"

namespace GameCore::City {

static GameCore::Map::Plot::CityAttributes ms_empty;

// Linux XP2 RVA 0x286dc00
const GameCore::City::Instance * CManager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    return kCityID.IsValid() ? GetCity(kCityID.GetOwner(), kCityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dc40
const GameCore::City::Instance * CManager::GetCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286dc80
const GameCore::City::Instance * CManager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto cityID = Map::Get().GetCities().GetCity(kLocation);
    return cityID.IsValid() ? GetCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dd00
const GameCore::City::Instance * CManager::GetCityAt(uint uiPlotIndex) {
    const auto cityID = Map::Get().GetCities().GetCity(uiPlotIndex);
    return cityID.IsValid() ? GetCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286dd70
GameCore::City::IInstancePtr CManager::GetCity(const GameCore::Interfaces::ICore & kParent,
                                                const GameCore::Player::ComponentID & kCityID) {
    if (kCityID.IsValid()) {
        if (kParent.IsFinalKindOf(0)) {
            GameCore::City::Instance * city = nullptr;
            const auto* player = Player::Manager::Get().GetValidPlayer(kCityID.GetOwner());
            if (player != nullptr) {
                city = player->GetCities().Find(kCityID.GetID());
            }
            if (city != nullptr) {
                return GameCore::City::IInstancePtr(new GameCore::Exports::City(city));
            }
        } else {
            const GameCore::Cache::City::Instance * city = nullptr;
            const auto* player = GameCore::Cache::Player::Manager::GetInstance().GetValidPlayer(kCityID.GetOwner());
            if (player != nullptr) {
                city = player->GetCities().Find(kCityID.GetID());
            }
            if (city != nullptr) {
                return GameCore::City::IInstancePtr(new GameCore::Exports::City(city));
            }
        }
    }
    return GameCore::City::IInstancePtr();
}

// Linux XP2 RVA 0x286de80
GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  const GameCore::PlotCoord & kLocation) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(kLocation);
    return GetCity(kParent, cityID);
}

// Linux XP2 RVA 0x286dee0
GameCore::City::IInstancePtr CManager::GetCityAt(const GameCore::Interfaces::ICore & kParent,
                                                  uint uiPlotIndex) {
    const auto cityID = Map::GetInstance(kParent).GetCities().GetCity(uiPlotIndex);
    return GetCity(kParent, cityID);
}

// Linux XP2 RVA 0x286df40
GameCore::City::Instance * CManager::EditCity(GameCore::PlayerTypes ePlayer, uint uiCityID) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    return player ? player->EditCities().Find(uiCityID) : nullptr;
}

// Linux XP2 RVA 0x286df80
GameCore::City::Instance * CManager::EditCity(const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid()) return nullptr;
    return EditCity(kCityID.GetOwner(), kCityID.GetID());
}

// Linux XP2 RVA 0x286dfc0
GameCore::City::Instance * CManager::EditCityAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto cityID = Map::Get().GetCities().GetCity(kLocation);
    return cityID.IsValid() ? EditCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e040
GameCore::City::Instance * CManager::EditCityAt(uint uiPlotIndex) {
    const auto cityID = Map::Get().GetCities().GetCity(uiPlotIndex);
    return cityID.IsValid() ? EditCity(cityID.GetOwner(), cityID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e0b0
const GameCore::District::Instance * CManager::GetDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    if (kDistrictID.IsValid()) {
        const auto* player = Player::Manager::Get().GetValidPlayer(kDistrictID.GetOwner());
        if (player) return player->GetDistricts().Find(kDistrictID.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x286e110
const GameCore::District::Instance * CManager::GetDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID) {
    const auto* player = Player::Manager::Get().GetValidPlayer(ePlayer);
    return player ? player->GetDistricts().Find(uiDistrictID) : nullptr;
}

// Linux XP2 RVA 0x286e150
const GameCore::District::Instance * CManager::GetDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto districtID = Map::Get().GetCities().GetDistrict(kLocation);
    return districtID.IsValid() ? GetDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e1d0
const GameCore::District::Instance * CManager::GetDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? GetDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e240
GameCore::District::Instance * CManager::EditDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    if (!kDistrictID.IsValid()) return nullptr;
    return EditDistrict(kDistrictID.GetOwner(), kDistrictID.GetID());
}

// Linux XP2 RVA 0x286e280
GameCore::District::Instance * CManager::EditDistrict(GameCore::PlayerTypes ePlayer, uint uiDistrictID) {
    auto* player = Player::Manager::Edit().EditValidPlayer(ePlayer);
    return player ? player->EditDistricts().Find(uiDistrictID) : nullptr;
}

// Linux XP2 RVA 0x286e2c0
GameCore::District::Instance * CManager::EditDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return nullptr;
    const auto districtID = Map::Get().GetCities().GetDistrict(kLocation);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e340
GameCore::District::Instance * CManager::EditDistrictAt(uint uiPlotIndex) {
    const auto districtID = Map::Get().GetCities().GetDistrict(uiPlotIndex);
    return districtID.IsValid() ? EditDistrict(districtID.GetOwner(), districtID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x286e3b0
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(const GameCore::Map::Plot::Instance * pkPlot) {
    return pkPlot ? pkPlot->GetCityAttributes() : ms_empty;
}

// Linux XP2 RVA 0x286e3d0
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int iPlotIndex) {
    const auto* plot = Map::Get().GetPlot(iPlotIndex);
    if (plot) return plot->GetCityAttributes();
    return ms_empty;
}

// Linux XP2 RVA 0x286e400
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(int x, int y) {
    return GetAttributes(Map::Get().GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x286e430
const GameCore::Map::Plot::CityAttributes & CManager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    return GetAttributes(Map::Get().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x286e450
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(GameCore::Map::Plot::Instance * pkPlot) {
    return pkPlot->EditCityAttributes();
}

// Linux XP2 RVA 0x286e480
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int x, int y) {
    return EditAttributes(Map::Get().GetPlotIndex(x, y));
}

// Linux XP2 RVA 0x286e4b0
GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(const GameCore::PlotCoord & kLocation) {
    return EditAttributes(Map::Get().GetPlotIndex(kLocation));
}

// Linux XP2 RVA 0x286e4d0
const char * CManager::GetTypeName(const GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto* district = Definitions::GetDistrictDefinitions().At(
            static_cast<uint>(pkDistrict->GetType()));
        if (district) return district->GetName();
    }
    return "Unknown District Type";
}

// Linux XP2 RVA 0x286e590
const char * CManager::GetOwnerCivilizationAdjective(const GameCore::District::Instance * pkDistrict) {
    if (pkDistrict) {
        const auto ePlayer = pkDistrict->GetOwner();
        if (ePlayer != GameCore::PlayerTypes(-1)) {
            const auto * pkPlayer = Player::Manager::Get().GetValidPlayer(ePlayer);
            if (pkPlayer) {
                return pkPlayer->GetCivilizationAdjective();
            }
        }
    }
    return "Unknown Owner";
}

// Linux XP2 RVA 0x286e620
const char * CManager::GetName(const GameCore::City::Instance * pkCity) {
    if (pkCity && pkCity->GetName()) return pkCity->GetName();
    return "Unknown City";
}

// Linux XP2 RVA 0x286e650
const char * CManager::GetName(const GameCore::Player::ComponentID & kID) {
    if (kID.GetType() == static_cast<GameCore::Player::ComponentID::Type>(2)) return GetName(GetCity(kID));
    return "Unknown City";
}

// Linux XP2 RVA 0x286e710
GameCore::PlotCoord CManager::GetLocation(const GameCore::City::Instance * pkInstance) {
    if (pkInstance) return pkInstance->GetLocation();
    return GameCore::PlotCoord();
}

// Linux XP2 RVA 0x286e740
GameCore::PlotCoord CManager::GetLocation(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetLocation() : GameCore::PlotCoord();
}

// Linux XP2 RVA 0x286e770
GameCore::Player::CityID CManager::GetComponentID(const GameCore::City::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::CityID();
}

// Linux XP2 RVA 0x286e790
GameCore::Player::DistrictID CManager::GetComponentID(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::DistrictID();
}

GameCore::Map::Plot::CityAttributes & CManager::EditAttributes(int iPlotIndex) {
    return Map::Edit().EditPlot(iPlotIndex)->EditCityAttributes();
}

} // namespace GameCore::City
