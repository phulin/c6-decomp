#include "GameCore/City/InitializationParameters.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x263d980
InitializationParameters::InitializationParameters()
    : m_szName(""), m_bCapital(false), m_bOriginalCapital(false), m_iTurnCityFounded(-1) {}

} // namespace GameCore::City
