#include "GameCore/City/IInitializationParameters.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x263e210
IInitializationParameters::IInitializationParameters()
    : m_eTemplate(TemplateType(-1)), m_eOriginalOwner(PlayerTypes(-1)), m_eTransferType(CityTransferTypes(-1)) {}

} // namespace GameCore::City
