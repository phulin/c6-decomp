#include "auto/GameCore/Exports/CityCommands.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/ICityCommands1.hpp"
#include "GameCore/Exports/CityCommands.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Messages/CityCommand.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Exports/CityCommands.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b310
bool CityCommands::CanStart(
    const GameCore::Player::ComponentID& kCityOrDistrict,
    GameCore::City::Commands::Types::TypeHash eCommand,
    const ::Data::TypedVariantMap& kParameters,
    bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) {
    if (static_cast<unsigned int>(kCityOrDistrict.GetOwner()) < static_cast<unsigned int>(PlayerTypes::MAX_PLAYERS)) {
        const GameCore::Player::Instance& player =
            GameCore::Context::Globals::GetPlayer(kCityOrDistrict.GetOwner());
        const GameCore::City::Instance* city;
        const GameCore::District::Instance* district = nullptr;
        if (kCityOrDistrict.GetType() == GameCore::Player::ComponentID::DISTRICT) {
            district = player.GetDistricts().Find(kCityOrDistrict.GetID());
            if (!district) return false;
            city = player.GetCities().Find(district->GetCityID());
        } else {
            city = player.GetCities().Find(kCityOrDistrict.GetID());
        }
        if (city) {
            GameCore::City::Commands::Request request;
            if (GameCore::City::Commands::Manager::Get().MakeRequest(
                    eCommand, kParameters, &request)) {
                return GameCore::City::Commands::Manager::Edit().CanStart(
                    city, district, request, bIsExclusionTest, pkResults);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c7b470
void CityCommands::Request(
    const GameCore::Player::ComponentID& kCityOrDistrict,
    GameCore::City::Commands::Types::TypeHash eCommand,
    const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<unsigned int>(kCityOrDistrict.GetOwner()) >= static_cast<unsigned int>(PlayerTypes::MAX_PLAYERS)) return;

    const GameCore::Cache::Player::Instance& player =
        GameCore::Cache::Player::Manager::GetInstance().GetPlayer(
            kCityOrDistrict.GetOwner());
    if (!player.IsTurnActive()) return;

    GameCore::City::Commands::Request request;
    if (GameCore::City::Commands::Manager::Get().MakeRequest(
            eCommand, kParameters, &request)) {
        GameCore::Messages::CityCommand message;
        message.Init(kCityOrDistrict, request);
        GameCore::Messages::Manager::BroadcastMessage(message);
    }
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b300
void CityCommands::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7b2a0
void * CityCommands::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::ICityCommands1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7b270
CityCommands::CityCommands() {
    m_uiRefCount = 1;
}

// Linux XP2 RVA 0x2c7b590
unsigned int CityCommands::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
