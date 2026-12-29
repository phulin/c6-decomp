#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
