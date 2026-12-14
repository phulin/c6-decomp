#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map::Plot::Reflection {

class CityAttributes1 {
public:
    // XP2 declaration 0x27f8c50
    bool IsValid() const;
private:
    xp2::Type<"GameCore::Player::ComponentID::IDType"> m_idWorkingCity;  // 0x0
    xp2::Type<"GameCore::Player::ComponentID::IDType"> m_idOwningCity;  // 0x4
    xp2::Type<"GameCore::Player::ComponentID::IDType"> m_idDistrict;  // 0x8
    GameCore::Map::Plot::ValidDomainsType m_validDomains;  // 0xc
    uint32_t m_uiPlotYieldEffect;  // 0x10
    GameCore::Map::Plot::PackedPlayerType m_ePlayer;  // 0x14
    GameCore::Map::Plot::PackedBuildingType m_eWonderType;  // 0x16
};

} // namespace xp2::GameCore::Map::Plot::Reflection
