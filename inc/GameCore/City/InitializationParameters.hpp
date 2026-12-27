#pragma once

#include "Libraries.hpp"

#include "GameCore/City/IInitializationParameters.hpp"
#include "GameCore/LocalizationString.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"

namespace GameCore::City {

struct InitializationParameters : public GameCore::City::IInitializationParameters {
    GameCore::LocalizationString m_szName;
    bool m_bCapital;
    bool m_bOriginalCapital;
    int m_iTurnCityFounded;
    // XP2 declaration 0x263d980
    InitializationParameters();
};

} // namespace GameCore::City
