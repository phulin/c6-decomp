#include "GameCore/Definition/Unit_RebellionTag.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221e590
void Unit_RebellionTag::SetForbiddenTag(const char* forbiddenTag) {
    if (forbiddenTag) m_ForbiddenTag = forbiddenTag;
    else m_ForbiddenTag.reset();
}

// Linux XP2 RVA 0x221e5f0
void Unit_RebellionTag::SetTag(const char* tag) {
    m_Tag = tag ? tag : "";
}

// Linux XP2 RVA 0x2277290
Unit_RebellionTag::Unit_RebellionTag() = default;

// Linux XP2 RVA 0x2281b30
// Linux XP2 RVA 0x2281b60
Unit_RebellionTag::~Unit_RebellionTag() = default;

// Linux XP2 RVA 0x231ed80
void Unit_RebellionTag::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22772f0
    void Unit_RebellionTag::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x23109f0
    void Unit_RebellionTag::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2277300
    void Unit_RebellionTag::SetNumCreated(std::int32_t numCreated) { m_NumCreated = numCreated; }

    // Linux XP2 RVA 0x2277310
    void Unit_RebellionTag::SetRebellionLevel(std::int32_t rebellionLevel) { m_RebellionLevel = rebellionLevel; }

    // Linux XP2 RVA 0x2879380
    [[nodiscard]] const char* Unit_RebellionTag::GetForbiddenTag() const { return m_ForbiddenTag ? m_ForbiddenTag->c_str() : nullptr; }

    // Linux XP2 RVA 0x2879370
    [[nodiscard]] const char* Unit_RebellionTag::GetTag() const { return m_Tag.c_str(); }

    // Linux XP2 RVA 0x2879360
    [[nodiscard]] std::int32_t Unit_RebellionTag::GetNumCreated() const { return m_NumCreated; }

    // Linux XP2 RVA 0x2879350
    [[nodiscard]] std::int32_t Unit_RebellionTag::GetRebellionLevel() const { return m_RebellionLevel; }

}
