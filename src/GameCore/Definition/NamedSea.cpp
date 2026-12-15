#include "GameCore/Definition/NamedSea.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22042d0
void NamedSea::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22042f0
void NamedSea::SetNamedSeaType(const char* namedSeaType) {
    m_NamedSeaType = namedSeaType ? namedSeaType : "";
    m_NamedSeaTypeHash = namedSeaType ? GameCore::Utilities::MakeHash(namedSeaType) : 0;
}

// Linux XP2 RVA 0x2240970
NamedSea::NamedSea() = default;

// Linux XP2 RVA 0x227e590
// Linux XP2 RVA 0x227e5d0
NamedSea::~NamedSea() = default;

// Linux XP2 RVA 0x231d280
void NamedSea::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d2b0
const char* NamedSea::GetTypeName() const {
    return m_NamedSeaType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a470
    [[nodiscard]] std::int32_t NamedSea::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22409e0
    void NamedSea::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ec640
    void NamedSea::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a490
    void NamedSea::SetSeaCivilizations(CivilizationReferenceCollection&& seaCivilizations) { m_SeaCivilizations = std::move(seaCivilizations); }

    // Linux XP2 RVA 0x2df29a0
    [[nodiscard]] const char* NamedSea::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2df2ff0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedSea::GetSeaCivilizations() const { return m_SeaCivilizations; }

    // Linux XP2 RVA 0x2df2f70
    [[nodiscard]] std::uint32_t NamedSea::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22ecb70
    [[nodiscard]] std::uint32_t NamedSea::GetTypeHash() const { return m_NamedSeaTypeHash; }

}
