#include "GameCore/Definition/NamedLake.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203990
void NamedLake::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x22039b0
void NamedLake::SetNamedLakeType(const char* namedLakeType) {
    m_NamedLakeType = namedLakeType ? namedLakeType : "";
    m_NamedLakeTypeHash = namedLakeType ? GameCore::Utilities::MakeHash(namedLakeType) : 0;
}

// Linux XP2 RVA 0x223fcf0
NamedLake::NamedLake() = default;

// Linux XP2 RVA 0x227e2d0
// Linux XP2 RVA 0x227e310
NamedLake::~NamedLake() = default;

// Linux XP2 RVA 0x231d140
void NamedLake::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d170
const char* NamedLake::GetTypeName() const {
    return m_NamedLakeType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229a030
    [[nodiscard]] std::int32_t NamedLake::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223fd60
    void NamedLake::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e9980
    void NamedLake::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x229a050
    void NamedLake::SetLakeCivilizations(CivilizationReferenceCollection&& lakeCivilizations) { m_LakeCivilizations = std::move(lakeCivilizations); }

    // Linux XP2 RVA 0x2df2d70
    [[nodiscard]] const DefinitionReferenceCollection<Civilization>& NamedLake::GetLakeCivilizations() const { return m_LakeCivilizations; }

    // Linux XP2 RVA 0x2df2900
    [[nodiscard]] const char* NamedLake::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2df2cf0
    [[nodiscard]] std::uint32_t NamedLake::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22e9eb0
    [[nodiscard]] std::uint32_t NamedLake::GetTypeHash() const { return m_NamedLakeTypeHash; }

}
