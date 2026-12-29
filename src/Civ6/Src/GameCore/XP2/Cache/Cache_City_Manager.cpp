#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Districts.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c100
const GameCore::Cache::City::Instance * Manager::GetCity(const GameCore::Player::ComponentID & kCityID) {
    if (!kCityID.IsValid() || !Player::Manager::GetInstance().IsValid(kCityID.GetOwner())) return nullptr;
    return Context::GetPlayer(kCityID.GetOwner()).GetCities().Find(kCityID.GetID());
}

// Linux XP2 RVA 0x271c4b0
bool Manager::CanStartOperation(const GameCore::Player::ComponentID & kCity,
                                GameCore::City::Operations::Types::TypeHash eOperation,
                                const ::Data::TypedVariantMap & kParameters,
                                bool bIsExclusionTest,
                                ::Data::TypedVariantMap * pkResults) {
    bool canStart = false;
    if (static_cast<unsigned int>(kCity.GetOwner()) < 64) {
        const auto & player = GameCore::Context::Globals::GetPlayer(kCity.GetOwner());
        const auto * city = player.GetCities().Find(kCity.GetID());
        if (city) {
            GameCore::City::Operations::Request request;
            if (GameCore::City::Operations::Manager::Get().MakeRequest(eOperation, kParameters, &request)) {
                GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
                canStart = GameCore::City::Operations::Manager::Get().CanStart(
                    city, request, bIsExclusionTest, pkResults);
                GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
            }
        }
    }
    return canStart;
}

// Linux XP2 RVA 0x271c5c0
void Manager::RequestOperation(const GameCore::Player::ComponentID & kCity,
                               GameCore::City::Operations::Types::TypeHash eOperation,
                               const ::Data::TypedVariantMap & kParameters) {
    if (static_cast<unsigned int>(kCity.GetOwner()) >= 64) return;
    const auto & player = GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kCity.GetOwner());
    if (!player.IsTurnActive() && !player.CanUnreadyTurn()) return;

    GameCore::City::Operations::Request request;
    if (!GameCore::City::Operations::Manager::Get().MakeRequest(eOperation, kParameters, &request)) return;
    GameCore::Messages::CityOperation message;
    message.Init(kCity, request);
    GameCore::Messages::Manager::BroadcastMessage(message);
}

// Linux XP2 RVA 0x271c6c0
bool Manager::CanStartCommand(const GameCore::Player::ComponentID & kCityOrDistrict,
                              GameCore::City::Commands::Types::TypeHash eCommand,
                              const ::Data::TypedVariantMap & kParameters,
                              bool bIsExclusionTest,
                              ::Data::TypedVariantMap * pkResults) {
    if (static_cast<unsigned int>(kCityOrDistrict.GetOwner()) < 64) {
        const auto & player = GameCore::Context::Globals::GetPlayer(kCityOrDistrict.GetOwner());
        const GameCore::City::Instance * city;
        const GameCore::District::Instance * district = nullptr;
        if (kCityOrDistrict.GetType() == GameCore::Player::ComponentID::DISTRICT) {
            district = player.GetDistricts().Find(kCityOrDistrict.GetID());
            if (district) city = player.GetCities().Find(district->GetCityID());
            else city = nullptr;
        } else {
            city = player.GetCities().Find(kCityOrDistrict.GetID());
        }
        if (city) {
            GameCore::City::Commands::Request request;
            if (GameCore::City::Commands::Manager::Edit().MakeRequest(eCommand, kParameters, &request)) {
                return GameCore::City::Commands::Manager::Edit().CanStart(
                    city, district, request, bIsExclusionTest, pkResults);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x271c820
void Manager::RequestCommand(const GameCore::Player::ComponentID & kCityOrDistrict,
                             GameCore::City::Commands::Types::TypeHash eCommand,
                             const ::Data::TypedVariantMap & kParameters) {
    if (static_cast<unsigned int>(kCityOrDistrict.GetOwner()) >= 64) return;
    const auto & player = GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kCityOrDistrict.GetOwner());
    if (!player.IsTurnActive()) return;

    GameCore::City::Commands::Request request;
    if (!GameCore::City::Commands::Manager::Edit().MakeRequest(eCommand, kParameters, &request)) return;
    GameCore::Messages::CityCommand message;
    message.Init(kCityOrDistrict, request);
    GameCore::Messages::Manager::BroadcastMessage(message);
}

// Linux XP2 RVA 0x271c260
const GameCore::Cache::District::Instance * Manager::GetDistrictAt(const GameCore::PlotCoord & kLocation) {
    if (kLocation.IsValid()) {
        const GameCore::Player::ComponentID kDistrict = Context::GetMap().GetCities().GetDistrict(kLocation);
        if (kDistrict.IsValid())
            return Context::GetPlayer(kDistrict.GetPlayer()).GetDistricts().Find(kDistrict.GetID());
    }
    return nullptr;
}

// Linux XP2 RVA 0x271c170
const GameCore::Cache::City::Instance * Manager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    if (kLocation.IsValid()) {
        auto city = GameCore::Cache::Context::GetMap().GetCities().GetCity(kLocation);
        if (city.IsValid()) return GameCore::Cache::Context::GetPlayer(city.GetPlayer()).GetCities().Find(city.GetID());
        return nullptr;
    }
    return nullptr;
}

// Linux XP2 RVA 0x271c1f0
const GameCore::Cache::District::Instance * Manager::GetDistrict(const GameCore::Player::ComponentID & kDistrictID) {
    const auto valid = kDistrictID.IsValid();
    auto& instance = GameCore::Cache::Player::Manager::GetInstance();
    if (valid && instance.IsValid(kDistrictID.GetOwner())) {
        auto& districts = GameCore::Cache::Context::GetPlayer(kDistrictID.GetOwner()).GetDistricts();
        return districts.Find(kDistrictID.GetID());
    }
    return nullptr;
}

} // namespace GameCore::Cache::City

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

namespace GameCore::Cache::City {

const Map::Plot::CityAttributes& Manager::GetAttributes(const Map::Plot::Instance* plot) {
    if (plot) return plot->GetCityAttributes();
    static const Map::Plot::CityAttributes empty;
    return empty;
}

} // namespace GameCore::Cache::City
#endif

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c410
int Manager::GetCityIndexFromPlot(const GameCore::Player::ComponentID& kCityID, const PlotCoord& kPlot) {
    if (const auto* pkCity = GetCity(kCityID)) {
        const auto& kMap = Context::GetMap();
        return GameCore::City::CityHexspace::GetCityIndexFromPlot(pkCity->GetLocation(), kPlot, kMap.GetGridWidth(),
                                                                kMap.GetGridHeight(), kMap.IsWrapX(), kMap.IsWrapY());
    }
    return -1;
}

const GameCore::Cache::Map::Plot::CityAttributes & Manager::GetAttributes(const GameCore::PlotCoord & kLocation) {
    return GetAttributes(GameCore::Cache::Context::GetMap().GetPlotIndex(kLocation));
}

const GameCore::Cache::Map::Plot::CityAttributes & Manager::GetAttributes(int x, int y) {
    return GetAttributes(GameCore::Cache::Context::GetMap().GetPlotIndex(x, y));
}

} // namespace GameCore::Cache::City
