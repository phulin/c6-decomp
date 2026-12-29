#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
namespace GameCore::Unit {
inline InitializationParameters::InitializationParameters() : m_eTemplate(NO_TEMPLATE), m_eUnitTypeHash(~0u), m_uiID(~0u), m_uiFormationID(~0u),
      m_bDoNotName(false), m_StartsLevied(false) {}
}
