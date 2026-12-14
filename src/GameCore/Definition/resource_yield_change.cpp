#include "GameCore/Definition/resource_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216720
void Resource_YieldChange::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2216740
void Resource_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x226cf90
Resource_YieldChange::Resource_YieldChange() = default;

// Linux XP2 RVA 0x227ff80
// Linux XP2 RVA 0x227ffb0
Resource_YieldChange::~Resource_YieldChange() = default;

// Linux XP2 RVA 0x231dfb0
void Resource_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
