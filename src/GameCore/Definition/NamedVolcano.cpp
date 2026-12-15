#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2204520
void NamedVolcano::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2204540
void NamedVolcano::SetNamedVolcanoType(const char* namedVolcanoType) {
    m_NamedVolcanoType = namedVolcanoType ? namedVolcanoType : "";
    m_NamedVolcanoTypeHash = namedVolcanoType ? GameCore::Utilities::MakeHash(namedVolcanoType) : 0;
}

// Linux XP2 RVA 0x2240c90
NamedVolcano::NamedVolcano() = default;

// Linux XP2 RVA 0x227e640
// Linux XP2 RVA 0x227e680
NamedVolcano::~NamedVolcano() = default;

// Linux XP2 RVA 0x231d2d0
void NamedVolcano::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d300
const char* NamedVolcano::GetTypeName() const {
    return m_NamedVolcanoType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a580
    [[nodiscard]] std::int32_t NamedVolcano::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2240d00
    void NamedVolcano::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ed170
    void NamedVolcano::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a5a0
    void NamedVolcano::SetVolcanoCivilizations(CivilizationReferenceCollection&& volcanoCivilizations) { m_VolcanoCivilizations = std::move(volcanoCivilizations); }

    // Linux XP2 RVA 0x295dee0
    [[nodiscard]] const char* NamedVolcano::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2dd96e0
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedVolcano::GetVolcanoCivilizations() const { return m_VolcanoCivilizations; }

    // Linux XP2 RVA 0x2907600
    [[nodiscard]] std::uint32_t NamedVolcano::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22ed6a0
    [[nodiscard]] std::uint32_t NamedVolcano::GetTypeHash() const { return m_NamedVolcanoTypeHash; }

}
