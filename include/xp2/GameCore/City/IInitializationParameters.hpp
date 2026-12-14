#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::City {

class IInitializationParameters {
public:
    // XP2 declaration 0x263e210
    IInitializationParameters();
private:
    GameCore::City::TemplateType m_eTemplate;  // 0x0
    GameCore::PlayerTypes m_eOriginalOwner;  // 0x4
    GameCore::CityTransferTypes m_eTransferType;  // 0x8
};

} // namespace xp2::GameCore::City
