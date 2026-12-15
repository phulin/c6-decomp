#include "GameCore/Unit/InitializationParameters.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x21c0fb0
InitializationParameters::InitializationParameters()
    : m_eTemplate(TemplateType{-1}), m_eUnitTypeHash(~0u), m_uiID(~0u), m_uiFormationID(~0u),
      m_CityID(), m_bDoNotName(false), m_StartsLevied(false) {}

} // namespace GameCore::Unit
