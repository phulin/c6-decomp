#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResourceCorporation.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ResourceCorporation.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x2215600
void ResourceCorporation::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e010
const char * ResourceCorporation::GetTypeName() const {
    return m_ResourceType.c_str();
}





} // namespace GameCore::Definition
