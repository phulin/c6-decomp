#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203be0
void NamedMountain::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2203c00
void NamedMountain::SetNamedMountainType(const char* namedMountainType) {
    m_NamedMountainType = namedMountainType ? namedMountainType : "";
    m_NamedMountainTypeHash = namedMountainType ? GameCore::Utilities::MakeHash(namedMountainType) : 0;
}

// Linux XP2 RVA 0x2240010
NamedMountain::NamedMountain() = default;

// Linux XP2 RVA 0x227e380
// Linux XP2 RVA 0x227e3c0
NamedMountain::~NamedMountain() = default;

// Linux XP2 RVA 0x231d190
void NamedMountain::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d1c0
const char* NamedMountain::GetTypeName() const {
    return m_NamedMountainType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a140
    [[nodiscard]] std::int32_t NamedMountain::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240080
    void NamedMountain::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ea4b0
    void NamedMountain::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a160
    void NamedMountain::SetMountainCivilizations(CivilizationReferenceCollection&& mountainCivilizations) { m_MountainCivilizations = std::move(mountainCivilizations); }

    // Linux XP2 RVA 0x2df2c30
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedMountain::GetMountainCivilizations() const { return m_MountainCivilizations; }

    // Linux XP2 RVA 0x295dc80
    [[nodiscard]] const char* NamedMountain::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x295db10
    [[nodiscard]] std::uint32_t NamedMountain::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22ea9e0
    [[nodiscard]] std::uint32_t NamedMountain::GetTypeHash() const { return m_NamedMountainTypeHash; }

}
