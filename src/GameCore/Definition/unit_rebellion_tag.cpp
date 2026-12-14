#include "GameCore/Definition/unit_rebellion_tag.hpp"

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
