#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Era_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Era_XP2.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8110
void Era_XP2::SetEraType(const char * eraType) {
    if (eraType) {
        m_EraType = eraType;
        m_EraTypeHash = GameCore::Utilities::MakeHash(eraType);
    } else {
        m_EraType.Empty();
        m_EraTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231be80
const char * Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}











} // namespace GameCore::Definition
