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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2320480
    [[nodiscard]] std::int32_t Resource_Condition::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226c4f0
    void Resource_Condition::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fd4c0
    void Resource_Condition::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22fd9f0
    [[nodiscard]] std::uint32_t Resource_Condition::GetTypeHash() const { return m_ResourceTypeHash; }

    // Linux XP2 RVA 0x226c500
    void Resource_Condition::SetIsUnlocksFromEffect(bool unlocksFromEffect) { m_UnlocksFromEffect = unlocksFromEffect; }

    // Linux XP2 RVA 0x23204a0
    void Resource_Condition::SetResourceReference(const Resource* resourceReference) { m_ResourceReference = resourceReference; }

    // Linux XP2 RVA 0x2b74850
    [[nodiscard]] bool Resource_Condition::IsUnlocksFromEffect() const { return m_UnlocksFromEffect; }

    // Linux XP2 RVA 0x2b74840
    [[nodiscard]] std::uint32_t Resource_Condition::GetResourceTypeHash() const { return m_ResourceTypeHash; }

}
