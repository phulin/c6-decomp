#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Unit {

class InitializationParameters {
public:
    // XP2 declaration 0x21c0fb0
    InitializationParameters();
private:
    GameCore::Unit::TemplateType m_eTemplate;  // 0x0
    unsigned int m_eUnitTypeHash;  // 0x4
    GameCore::IDType m_uiID;  // 0x8
    unsigned int m_uiFormationID;  // 0xc
    xp2::Type<"GameCore::Player::CityID"> m_CityID;  // 0x10
    bool m_bDoNotName;  // 0x18
    bool m_StartsLevied;  // 0x19
};

} // namespace xp2::GameCore::Unit
