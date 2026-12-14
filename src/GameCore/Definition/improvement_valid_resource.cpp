#include "GameCore/Definition/improvement_valid_resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2200b40
void Improvement_ValidResource::SetImprovementType(const char* improvementType) {
    m_ImprovementType = improvementType ? improvementType : "";
}

// Linux XP2 RVA 0x2200b60
void Improvement_ValidResource::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x223ce80
Improvement_ValidResource::Improvement_ValidResource() = default;

// Linux XP2 RVA 0x227d920
// Linux XP2 RVA 0x227d950
Improvement_ValidResource::~Improvement_ValidResource() = default;

// Linux XP2 RVA 0x231cb70
void Improvement_ValidResource::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
