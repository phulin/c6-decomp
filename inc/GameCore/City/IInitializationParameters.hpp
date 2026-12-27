#pragma once

#include "Libraries.hpp"

#include "GameCore/City/TemplateType.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::City {

struct IInitializationParameters {
    GameCore::City::TemplateType m_eTemplate;
    GameCore::PlayerTypes m_eOriginalOwner;
    GameCore::CityTransferTypes m_eTransferType;
    // XP2 declaration 0x263e210
    IInitializationParameters();
};

} // namespace GameCore::City
