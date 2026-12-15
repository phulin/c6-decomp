#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203740
void NamedDesert::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203760
void NamedDesert::SetNamedDesertType(const char* namedDesertType) {
    m_NamedDesertType = namedDesertType ? namedDesertType : "";
    m_NamedDesertTypeHash = namedDesertType ? GameCore::Utilities::MakeHash(namedDesertType) : 0;
}

// Linux XP2 RVA 0x223f9d0
NamedDesert::NamedDesert() = default;

// Linux XP2 RVA 0x227e220
// Linux XP2 RVA 0x227e260
NamedDesert::~NamedDesert() = default;

// Linux XP2 RVA 0x231d0f0
void NamedDesert::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d120
const char* NamedDesert::GetTypeName() const {
    return m_NamedDesertType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2299f20
    [[nodiscard]] std::int32_t NamedDesert::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223fa40
    void NamedDesert::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e8e50
    void NamedDesert::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2299f40
    void NamedDesert::SetDesertCivilizations(CivilizationReferenceCollection&& desertCivilizations) { m_DesertCivilizations = std::move(desertCivilizations); }

    // Linux XP2 RVA 0x2df2b00
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedDesert::GetDesertCivilizations() const { return m_DesertCivilizations; }

    // Linux XP2 RVA 0x295da60
    [[nodiscard]] const char* NamedDesert::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x295d8f0
    [[nodiscard]] std::uint32_t NamedDesert::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22e9380
    [[nodiscard]] std::uint32_t NamedDesert::GetTypeHash() const { return m_NamedDesertTypeHash; }

}
