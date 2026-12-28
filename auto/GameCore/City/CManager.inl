#pragma once
#include "GameCore/City/CManager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Exports/City.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/DistrictID.hpp"
namespace GameCore::City {
inline GameCore::Player::CityID CManager::GetComponentID(const GameCore::City::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::CityID();
}
}
namespace GameCore::City {
inline GameCore::Player::DistrictID CManager::GetComponentID(const GameCore::District::Instance * pkInstance) {
    return pkInstance ? pkInstance->GetComponentID() : GameCore::Player::DistrictID();
}
}
