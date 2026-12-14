#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::Unit {

class InitializationParameters {
public:
    // XP2 declaration 0x21c0fb0
    InitializationParameters();
private:
    GameCore::Unit::TemplateType m_eTemplate;  // 0x0
    unsigned int m_eUnitTypeHash;  // 0x4
    GameCore::IDType m_uiID;  // 0x8
    unsigned int m_uiFormationID;  // 0xc
    GameCore::Player::CityID m_CityID;  // 0x10
    bool m_bDoNotName;  // 0x18
    bool m_StartsLevied;  // 0x19
};

} // namespace GameCore::Unit
