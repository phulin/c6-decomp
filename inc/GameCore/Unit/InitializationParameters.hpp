#pragma once

#include "Libraries.hpp"

#include "GameCore/IDType.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Unit/TemplateType.hpp"
#include "uint.hpp"

namespace GameCore::Unit {

struct InitializationParameters {
    GameCore::Unit::TemplateType m_eTemplate;
    uint m_eUnitTypeHash;
    GameCore::IDType m_uiID;
    uint m_uiFormationID;
    GameCore::Player::CityID m_CityID;
    bool m_bDoNotName;
    bool m_StartsLevied;
    // XP2 declaration 0x21c0fb0
    InitializationParameters();
};

} // namespace GameCore::Unit
