#include "GameCore/Definition/Resource_Condition.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215980
void Resource_Condition::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x226c4b0
Resource_Condition::Resource_Condition() = default;

// Linux XP2 RVA 0x227fd80
// Linux XP2 RVA 0x227fdb0
Resource_Condition::~Resource_Condition() = default;

// Linux XP2 RVA 0x231ddd0
void Resource_Condition::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231de00
const char* Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition
