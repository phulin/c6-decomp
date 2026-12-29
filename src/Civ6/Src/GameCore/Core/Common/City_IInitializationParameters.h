#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City {

enum TemplateType { NO_TEMPLATE = -1, };

} // namespace GameCore::City

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

struct IInitializationParameters {
    GameCore::City::TemplateType m_eTemplate;
    GameCore::PlayerTypes m_eOriginalOwner;
    GameCore::CityTransferTypes m_eTransferType;
    // XP2 declaration 0x263e210
    IInitializationParameters();
};

} // namespace GameCore::City
