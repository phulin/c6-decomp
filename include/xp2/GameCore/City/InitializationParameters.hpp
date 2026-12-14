#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/City/IInitializationParameters.hpp"

namespace xp2::GameCore::City {

class InitializationParameters : public GameCore::City::IInitializationParameters {
public:
    // XP2 declaration 0x263d980
    InitializationParameters();
    // XP2 declaration 0x263da80
    ~InitializationParameters();
private:
    GameCore::LocalizationString m_szName;  // 0x10
    bool m_bCapital;  // 0x18
    bool m_bOriginalCapital;  // 0x19
    int m_iTurnCityFounded;  // 0x1c
};

} // namespace xp2::GameCore::City
