#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_MODE.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d600
const char * Project_MODE::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void Project_MODE::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Clear();
        m_ResourceTypeHash = 0;
    }
}

} // namespace GameCore::Definition
