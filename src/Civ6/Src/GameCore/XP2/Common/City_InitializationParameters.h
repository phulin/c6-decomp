#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
#include "Civ6/Src/GameCore/Shared/GameCore_InternalTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::City {

struct InitializationParameters : public GameCore::City::IInitializationParameters {
    GameCore::LocalizationString m_szName;
    bool m_bCapital;
    bool m_bOriginalCapital;
    int m_iTurnCityFounded;
    // XP2 declaration 0x263d980
    InitializationParameters();
};

inline InitializationParameters::InitializationParameters()
    : m_szName(""), m_bCapital(false), m_bOriginalCapital(false), m_iTurnCityFounded(-1) {}
}
