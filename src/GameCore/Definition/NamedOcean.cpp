#include "GameCore/Definition/NamedOcean.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203e30
void NamedOcean::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203e50
void NamedOcean::SetNamedOceanType(const char* namedOceanType) {
    m_NamedOceanType = namedOceanType ? namedOceanType : "";
    m_NamedOceanTypeHash = namedOceanType ? GameCore::Utilities::MakeHash(namedOceanType) : 0;
}

// Linux XP2 RVA 0x2240330
NamedOcean::NamedOcean() = default;

// Linux XP2 RVA 0x227e430
// Linux XP2 RVA 0x227e470
NamedOcean::~NamedOcean() = default;

// Linux XP2 RVA 0x231d1e0
void NamedOcean::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d210
const char* NamedOcean::GetTypeName() const {
    return m_NamedOceanType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a250
    [[nodiscard]] std::int32_t NamedOcean::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22403a0
    void NamedOcean::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22eafe0
    void NamedOcean::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a270
    void NamedOcean::SetOceanCivilizations(CivilizationReferenceCollection&& oceanCivilizations) { m_OceanCivilizations = std::move(oceanCivilizations); }

    // Linux XP2 RVA 0x2df2a30
    [[nodiscard]] const char* NamedOcean::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2df2eb0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedOcean::GetOceanCivilizations() const { return m_OceanCivilizations; }

    // Linux XP2 RVA 0x2df2e30
    [[nodiscard]] std::uint32_t NamedOcean::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22eb510
    [[nodiscard]] std::uint32_t NamedOcean::GetTypeHash() const { return m_NamedOceanTypeHash; }

}
