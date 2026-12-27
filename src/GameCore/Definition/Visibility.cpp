#include "String/BasicT.inl"
#include "GameCore/Definition/Visibility.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Visibility.cpp.h"













namespace GameCore::Definition {



// Linux XP2 RVA 0x221efd0
void Visibility::SetVisibilityType(const char * visibilityType) {
    if (visibilityType) {
        m_VisibilityType = visibilityType;
        m_VisibilityTypeHash = GameCore::Utilities::MakeHash(visibilityType);
    } else {
        m_VisibilityType.Empty();
        m_VisibilityTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231f2f0
const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}



} // namespace GameCore::Definition
