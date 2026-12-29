#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.parts/CityCommands.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityCommands.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
