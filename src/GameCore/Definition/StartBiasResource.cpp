#include "GameCore/Definition/StartBiasResource.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217d40
void StartBiasResource::SetCivilizationType(const char* civilizationType) {
    m_CivilizationType = civilizationType ? civilizationType : "";
    m_CivilizationTypeHash = civilizationType ? GameCore::Utilities::MakeHash(civilizationType) : 0;
}

// Linux XP2 RVA 0x2217d80
void StartBiasResource::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x226e790
StartBiasResource::StartBiasResource() = default;

// Linux XP2 RVA 0x22804a0
// Linux XP2 RVA 0x22804d0
StartBiasResource::~StartBiasResource() = default;

// Linux XP2 RVA 0x231e480
void StartBiasResource::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
