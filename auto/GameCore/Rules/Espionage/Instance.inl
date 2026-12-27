#pragma once
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
namespace GameCore::Rules::Espionage {
inline void Instance::DisplaceSpiesOnAlliance(const City::Instance* city, PlayerTypes ally) {
    if (city && ally != PlayerTypes::NO_PLAYER)
        DisplacePlayerSpiesFromCity(city, ally, EspionageCityDisplacementReasonTypes::DISPLACEMENT_REASON_ALLIANCE);
}
}
