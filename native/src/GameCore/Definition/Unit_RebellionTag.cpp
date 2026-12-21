#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x22772f0
void GameCore::Definition::Unit_RebellionTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277300
void GameCore::Definition::Unit_RebellionTag::SetNumCreated(int32 numCreated) {
    this->m_NumCreated = numCreated;
}

// Linux XP2 RVA 0x2277310
void GameCore::Definition::Unit_RebellionTag::SetRebellionLevel(int32 rebellionLevel) {
    this->m_RebellionLevel = rebellionLevel;
}

// Linux XP2 RVA 0x23109f0
void GameCore::Definition::Unit_RebellionTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2879350
int32 GameCore::Definition::Unit_RebellionTag::GetRebellionLevel() const {
    return m_RebellionLevel;
}

// Linux XP2 RVA 0x2879360
int32 GameCore::Definition::Unit_RebellionTag::GetNumCreated() const {
    return m_NumCreated;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e590
void Unit_RebellionTag::SetForbiddenTag(const char * forbiddenTag) {
    if (forbiddenTag) m_ForbiddenTag = forbiddenTag;
    else m_ForbiddenTag.Clear();
}

// Linux XP2 RVA 0x221e5f0
void Unit_RebellionTag::SetTag(const char * tag) {
    if (tag) {
        m_Tag = tag;
    } else {
        m_Tag.Empty();
    }
}

// Linux XP2 RVA 0x231ed80
void Unit_RebellionTag::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2879370
const char * Unit_RebellionTag::GetTag() const { return m_Tag.c_str(); }

// Linux XP2 RVA 0x2879380
const char * Unit_RebellionTag::GetForbiddenTag() const { return m_ForbiddenTag.IsValid() ? m_ForbiddenTag.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2277290
Unit_RebellionTag::Unit_RebellionTag() = default;

// Linux XP2 RVA 0x2281b30
// Linux XP2 RVA 0x2281b60
Unit_RebellionTag::~Unit_RebellionTag() = default;

} // namespace GameCore::Definition
