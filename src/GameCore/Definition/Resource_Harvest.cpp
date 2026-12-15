#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2215e20
void Resource_Harvest::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2215e40
void Resource_Harvest::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x226c960
Resource_Harvest::Resource_Harvest() = default;

// Linux XP2 RVA 0x227fe40
// Linux XP2 RVA 0x227fe80
Resource_Harvest::~Resource_Harvest() = default;

// Linux XP2 RVA 0x231dec0
void Resource_Harvest::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x231f910
    [[nodiscard]] std::int32_t Resource_Harvest::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x226c9e0
    void Resource_Harvest::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22fe7f0
    void Resource_Harvest::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x226c9f0
    void Resource_Harvest::SetAmount(std::int32_t amount) { m_Amount = amount; }

    // Linux XP2 RVA 0x2320540
    void Resource_Harvest::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x21d6810
    [[nodiscard]] const Yield* Resource_Harvest::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2320570
    void Resource_Harvest::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x26d1530
    [[nodiscard]] const Technology* Resource_Harvest::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x21d6800
    [[nodiscard]] std::int32_t Resource_Harvest::GetAmount() const { return m_Amount; }

    // Linux XP2 RVA 0x2bcd370
    [[nodiscard]] std::uint32_t Resource_Harvest::GetYieldTypeHash() const { return m_YieldTypeHash; }

}
