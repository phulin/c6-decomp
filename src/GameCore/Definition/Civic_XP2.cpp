#include "String/BasicT.inl"
#include "GameCore/Definition/Civic_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Civic_XP2.cpp.h"













namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef810
void Civic_XP2::SetCivicType(const char * value) {
    if (value) {
        m_CivicType = value;
        m_CivicTypeHash = GameCore::Utilities::MakeHash(value);
    } else {
        m_CivicType.Empty();
        m_CivicTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231b300
const char * Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}



} // namespace GameCore::Definition
