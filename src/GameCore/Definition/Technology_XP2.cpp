#include "String/BasicT.inl"
#include "GameCore/Definition/Technology_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Technology_XP2.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x2219ac0
void Technology_XP2::SetTechnologyType(const char * value) {
    if (value) {
        m_TechnologyType = value;
        m_TechnologyTypeHash = GameCore::Utilities::MakeHash(value);
    } else {
        m_TechnologyType.Empty();
        m_TechnologyTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e8f0
const char * Technology_XP2::GetTypeName() const {
    return m_TechnologyType.c_str();
}



} // namespace GameCore::Definition
