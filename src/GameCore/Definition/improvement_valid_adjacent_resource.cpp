#include "GameCore/Definition/improvement_valid_adjacent_resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200540
void Improvement_ValidAdjacentResource::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200560
void Improvement_ValidAdjacentResource::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x223c470
Improvement_ValidAdjacentResource::Improvement_ValidAdjacentResource() = default;

// Linux XP2 RVA 0x227d7d0
// Linux XP2 RVA 0x227d800
Improvement_ValidAdjacentResource::~Improvement_ValidAdjacentResource() = default;

// Linux XP2 RVA 0x231cb30
void Improvement_ValidAdjacentResource::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
