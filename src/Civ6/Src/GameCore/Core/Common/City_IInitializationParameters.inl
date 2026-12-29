#pragma once

#include "Civ6/Src/GameCore/Core/Common/City_IInitializationParameters.h"
namespace GameCore::City {
inline IInitializationParameters::IInitializationParameters()
    : m_eTemplate(TemplateType(-1)), m_eOriginalOwner(PlayerTypes(-1)), m_eTransferType(CityTransferTypes(-1)) {}
}
