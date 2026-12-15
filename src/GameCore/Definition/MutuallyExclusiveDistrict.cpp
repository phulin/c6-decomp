#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203620
void MutuallyExclusiveDistrict::SetDistrict(const char* district) {
    m_District = district ? district : "";
}

// Linux XP2 RVA 0x2203640
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char* mutuallyExclusiveDistrict) {
    m_MutuallyExclusiveDistrict = mutuallyExclusiveDistrict ? mutuallyExclusiveDistrict : "";
}

// Linux XP2 RVA 0x223f760
MutuallyExclusiveDistrict::MutuallyExclusiveDistrict() = default;

// Linux XP2 RVA 0x227e1d0
// Linux XP2 RVA 0x227e200
MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict() = default;

// Linux XP2 RVA 0x231d0e0
void MutuallyExclusiveDistrict::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228eb40
    [[nodiscard]] std::int32_t MutuallyExclusiveDistrict::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223f7c0
    void MutuallyExclusiveDistrict::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22e8b30
    void MutuallyExclusiveDistrict::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2299eb0
    void MutuallyExclusiveDistrict::SetDistrictReference(const District* districtReference) { m_DistrictReference = districtReference; }

    // Linux XP2 RVA 0x2299ee0
    void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(const District* mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = mutuallyExclusiveDistrictReference; }

    // Linux XP2 RVA 0x285fcd0
    [[nodiscard]] const District* MutuallyExclusiveDistrict::GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

}
