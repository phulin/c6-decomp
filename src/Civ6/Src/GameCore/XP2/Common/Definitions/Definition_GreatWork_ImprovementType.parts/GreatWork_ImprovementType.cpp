#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.parts/GreatWork_ImprovementType.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_ImprovementType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_ImprovementType.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c7d0
const char * GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

void GreatWork_ImprovementType::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
        m_ResourceTypeHash = GameCore::Utilities::MakeHash(resourceType);
    } else {
        m_ResourceType.Clear();
        m_ResourceTypeHash = 0;
    }
}

} // namespace GameCore::Definition
