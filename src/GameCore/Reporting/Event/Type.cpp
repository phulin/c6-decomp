#include "GameCore/Reporting/Event/Type.hpp"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2021020
Type::Type(unsigned int hType) {
    m_hType = hType;
    m_hSubType = 0;
}

// Linux XP2 RVA 0x206dd00
Type::Type(unsigned int hType, unsigned int hSubType) {
    m_hType = hType;
    m_hSubType = hSubType;
}

} // namespace GameCore::Reporting::Event
