#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"

namespace GameCore::Reporting::ConfigurationEvent {

// Linux XP2 RVA 0x263d870
Type::Type(unsigned int hType, unsigned int hSubType)
    : m_hType(hType), m_hSubType(hSubType) {}

} // namespace GameCore::Reporting::ConfigurationEvent
