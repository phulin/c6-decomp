#include "String/BasicT.inl"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Visibility_XP2.cpp.h"











namespace GameCore::Definition {

// Linux XP2 RVA 0x221f0f0
void Visibility_XP2::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231f350
const char * Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}



} // namespace GameCore::Definition
