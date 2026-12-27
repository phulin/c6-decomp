#include "String/BasicT.inl"
#include "GameCore/Definition/Flavor.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Flavor.cpp.h"







namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9970
void Flavor::SetFlavorType(const char * flavorType) {
    if (flavorType) {
        m_FlavorType = flavorType;
        m_FlavorTypeHash = GameCore::Utilities::MakeHash(flavorType);
    } else {
        m_FlavorType.Empty();
        m_FlavorTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231c0d0
const char * Flavor::GetTypeName() const {
    return m_FlavorType.c_str();
}



} // namespace GameCore::Definition
