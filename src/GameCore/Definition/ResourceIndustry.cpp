#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResourceIndustry.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ResourceIndustry.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x2215820
void ResourceIndustry::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Empty();
        m_ResourceTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231e070
const char * ResourceIndustry::GetTypeName() const {
    return m_ResourceType.c_str();
}





} // namespace GameCore::Definition
