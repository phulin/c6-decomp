#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/StartEra_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226f0c0
void GameCore::Definition::StartEra_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226f0d0
void GameCore::Definition::StartEra_XP2::SetDiploVP(int32 diploVP) {
    this->m_DiploVP = diploVP;
}

// Linux XP2 RVA 0x2306e20
void GameCore::Definition::StartEra_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2307350
uint32 GameCore::Definition::StartEra_XP2::GetTypeHash() const {
    return m_EraTypeHash;
}

// Linux XP2 RVA 0x2b2c3b0
int32 GameCore::Definition::StartEra_XP2::GetDiploVP() const {
    return m_DiploVP;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22183e0
void StartEra_XP2::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Clear();
    m_EraTypeHash = eraType ? GameCore::Utilities::MakeHash(eraType) : 0;
}

// Linux XP2 RVA 0x231e5a0
void StartEra_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e5d0
const char * StartEra_XP2::GetTypeName() const {
    return m_EraType ? m_EraType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x226f080
StartEra_XP2::StartEra_XP2() = default;

// Linux XP2 RVA 0x22805e0
// Linux XP2 RVA 0x2280610
StartEra_XP2::~StartEra_XP2() = default;

} // namespace GameCore::Definition
