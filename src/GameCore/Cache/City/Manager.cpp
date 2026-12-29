#include "auto/GameCore/Cache/City/Manager.inl"
#include "GameCore/Map/PlotIndex.inl"
#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Plot/CityAttributes.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Cache/Player/Manager.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "GameCore/Cache/District/Instance.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Player/Districts.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "au/GameCore/Cache/City/Manager.cpp.h"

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

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c170
const GameCore::Cache::City::Instance * Manager::GetCityAt(const GameCore::PlotCoord & kLocation) {
    if (kLocation.IsValid()) {
        auto city = GameCore::Cache::Context::GetMap().GetCities().GetCity(kLocation);
        if (city.IsValid()) return GameCore::Cache::Context::GetPlayer(city.GetPlayer()).GetCities().Find(city.GetID());
        return nullptr;
    }
    return nullptr;
}

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {





} // namespace GameCore::Cache::City

namespace GameCore::Cache::City {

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
#include "GameCore/Map/Plot/CityAttributes.inl"
#include "GameCore/Cache/Map/Plot/Instance.hpp"

namespace GameCore::Cache::City {

const Map::Plot::CityAttributes& Manager::GetAttributes(const Map::Plot::Instance* plot) {
    if (plot) return plot->GetCityAttributes();
    static const Map::Plot::CityAttributes empty;
    return empty;
}

} // namespace GameCore::Cache::City
#endif
