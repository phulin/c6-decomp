#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.parts/CityOperations.auto.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.parts/ICvUnknown.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICityOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_CityOperations.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityOperation.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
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
