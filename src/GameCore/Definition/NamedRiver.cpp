#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204080
void NamedRiver::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22040a0
void NamedRiver::SetNamedRiverType(const char* namedRiverType) {
    m_NamedRiverType = namedRiverType ? namedRiverType : "";
    m_NamedRiverTypeHash = namedRiverType ? GameCore::Utilities::MakeHash(namedRiverType) : 0;
}

// Linux XP2 RVA 0x2240650
NamedRiver::NamedRiver() = default;

// Linux XP2 RVA 0x227e4e0
// Linux XP2 RVA 0x227e520
NamedRiver::~NamedRiver() = default;

// Linux XP2 RVA 0x231d230
void NamedRiver::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d260
const char* NamedRiver::GetTypeName() const {
    return m_NamedRiverType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a360
    [[nodiscard]] std::int32_t NamedRiver::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22406c0
    void NamedRiver::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ebb10
    void NamedRiver::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a380
    void NamedRiver::SetRiverCivilizations(CivilizationReferenceCollection&& riverCivilizations) { m_RiverCivilizations = std::move(riverCivilizations); }

    // Linux XP2 RVA 0x295dea0
    [[nodiscard]] const char* NamedRiver::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2dea2f0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedRiver::GetRiverCivilizations() const { return m_RiverCivilizations; }

    // Linux XP2 RVA 0x295dd30
    [[nodiscard]] std::uint32_t NamedRiver::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22ec040
    [[nodiscard]] std::uint32_t NamedRiver::GetTypeHash() const { return m_NamedRiverTypeHash; }

}
