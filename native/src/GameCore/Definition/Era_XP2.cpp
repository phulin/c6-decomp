#include "GameCore/Definition/Era_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2232f60
void GameCore::Definition::Era_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2232f80
void GameCore::Definition::Era_XP2::SetGrievanceDecayRate(int32 grievanceDecayRate) {
    this->m_GrievanceDecayRate = grievanceDecayRate;
}

// Linux XP2 RVA 0x2232f90
void GameCore::Definition::Era_XP2::SetTensionDecayRate(int32 tensionDecayRate) {
    this->m_TensionDecayRate = tensionDecayRate;
}

// Linux XP2 RVA 0x22c94d0
void GameCore::Definition::Era_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x22c9a00
uint32 GameCore::Definition::Era_XP2::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x29889e0
int32 GameCore::Definition::Era_XP2::GetGrievanceDecayRate() const {
    return m_GrievanceDecayRate;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8110
void Era_XP2::SetEraType(const char * eraType) {
    m_EraType = eraType ? eraType : "";
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x231be50
void Era_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231be80
const char * Era_XP2::GetTypeName() const {
    return m_EraType.c_str();
}

} // namespace GameCore::Definition
