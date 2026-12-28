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
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "Serialization/OStream.hpp"
inline void GameCore::Rules::Espionage::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Espionage {
inline void Instance::Write(::Serialization::OStream &) {}
}
namespace GameCore::Rules::Espionage {
inline uint Instance::GetID() const { return 0x34668093; }
}
namespace GameCore::Rules::Espionage {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
