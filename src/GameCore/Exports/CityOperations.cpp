#include "auto/GameCore/Exports/CityOperations.inl"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Interfaces/ICityOperations1.hpp"
#include "GameCore/Exports/CityOperations.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/City/Operations/Request.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/Exports/CityOperations.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7bf20
bool CityOperations::CanStart(
    const GameCore::Player::ComponentID& kCity,
    GameCore::City::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters,
    bool bIsExclusionTest,
    ::Data::TypedVariantMap* pkResults) {
    if (static_cast<uint>(kCity.GetOwner()) < static_cast<unsigned int>(PlayerTypes::MAX_PLAYERS)) {
        const GameCore::Player::Instance& kPlayer =
            GameCore::Context::Globals::GetPlayer(kCity.GetOwner());
        const GameCore::City::Instance* pkCity = kPlayer.GetCities().Find(kCity.GetID());
        if (pkCity) {
            GameCore::City::Operations::Request kRequest;
            if (GameCore::City::Operations::Manager::Get().MakeRequest(
                    eOperation, kParameters, &kRequest)) {
                return GameCore::City::Operations::Manager::Get().CanStart(
                    pkCity, kRequest, bIsExclusionTest, pkResults);
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x2c7c010
void CityOperations::Request(
    const GameCore::Player::ComponentID& kCity,
    GameCore::City::Operations::Types::TypeHash eOperation,
    const ::Data::TypedVariantMap& kParameters) {
    if (static_cast<uint>(kCity.GetOwner()) >= static_cast<unsigned int>(PlayerTypes::MAX_PLAYERS)) return;

    const auto& player = GameCore::Cache::Player::Manager::GetInstance().GetPlayer(kCity.GetOwner());
    if (!player.IsTurnActive()) return;

    GameCore::City::Operations::Request request;
    if (GameCore::City::Operations::Manager::Get().MakeRequest(
            eOperation, kParameters, &request)) {
        GameCore::Messages::CityOperation message;
        message.Init(kCity, request);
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

// Linux XP2 RVA 0x2c7bf10
void CityOperations::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c7beb0
void * CityOperations::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::ICityOperations1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c7be80
CityOperations::CityOperations() {
    m_uiRefCount = 1;
}

// Linux XP2 RVA 0x2c7c140
unsigned int CityOperations::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

} // namespace GameCore::Exports
