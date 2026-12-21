#include "String/BasicT.inl"
#include "GameCore/Definition/MutuallyExclusiveDistrict.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"

// Linux XP2 RVA 0x223f7c0
void GameCore::Definition::MutuallyExclusiveDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x228eb40
int32 GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22e8b30
void GameCore::Definition::MutuallyExclusiveDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203620
void MutuallyExclusiveDistrict::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
    } else {
        m_District.Empty();
    }
}

// Linux XP2 RVA 0x2203640
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict) {
    if (mutuallyExclusiveDistrict) {
        m_MutuallyExclusiveDistrict = mutuallyExclusiveDistrict;
    } else {
        m_MutuallyExclusiveDistrict.Empty();
    }
}

// Linux XP2 RVA 0x2299eb0
void MutuallyExclusiveDistrict::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }

// Linux XP2 RVA 0x2299ee0
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = mutuallyExclusiveDistrictReference; }

// Linux XP2 RVA 0x231d0e0
void MutuallyExclusiveDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x285fcd0
const GameCore::Definition::District * MutuallyExclusiveDistrict::GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }

// Linux XP2 RVA 0x223f760
MutuallyExclusiveDistrict::MutuallyExclusiveDistrict() = default;

// Linux XP2 RVA 0x227e1d0
// Linux XP2 RVA 0x227e200
MutuallyExclusiveDistrict::~MutuallyExclusiveDistrict() = default;

} // namespace GameCore::Definition
