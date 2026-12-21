#include "String/BasicT.inl"
#include "GameCore/Definition/AiScoutUse.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x210f9b0
uint32 GameCore::Definition::AiScoutUse::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x210f9c0
int32 GameCore::Definition::AiScoutUse::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2151410
uint32 GameCore::Definition::AiScoutUse::GetTypeHash() const {
    return m_ScoutUseTypeHash;
}

// Linux XP2 RVA 0x2221850
void GameCore::Definition::AiScoutUse::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22a9a90
void GameCore::Definition::AiScoutUse::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8cf0
void AiScoutUse::SetScoutUseType(const char * scoutUseType) {
    if (scoutUseType) {
        m_ScoutUseType = scoutUseType;
        m_ScoutUseTypeHash = GameCore::Utilities::MakeHash(scoutUseType);
    } else {
        m_ScoutUseType.Empty();
        m_ScoutUseTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231ab50
void AiScoutUse::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ab80
const char * AiScoutUse::GetTypeName() const {
    return m_ScoutUseType.c_str();
}

// Linux XP2 RVA 0x2221810
AiScoutUse::AiScoutUse() = default;

// Linux XP2 RVA 0x2278510
// Linux XP2 RVA 0x2278540
AiScoutUse::~AiScoutUse() = default;

} // namespace GameCore::Definition
