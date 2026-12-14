#pragma once

#include "XP2/Types.hpp"
#include "GameCore/City/IInitializationParameters.hpp"

namespace GameCore::City {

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

} // namespace GameCore::City
