#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1cd0
void Defeat::SetBlurb(const char* blurb) {
    m_Blurb = blurb ? blurb : "";
}

// Linux XP2 RVA 0x21f1cf0
void Defeat::SetDefeatType(const char* defeatType) {
    m_DefeatType = defeatType ? defeatType : "";
    m_DefeatTypeHash = defeatType ? GameCore::Utilities::MakeHash(defeatType) : 0;
}

// Linux XP2 RVA 0x21f1d30
void Defeat::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f1d50
void Defeat::SetRequirementSetId(const char* requirementSetId) {
    m_RequirementSetId = requirementSetId ? requirementSetId : "";
}

// Linux XP2 RVA 0x222b5c0
Defeat::Defeat() = default;

// Linux XP2 RVA 0x227a4d0
// Linux XP2 RVA 0x227a510
Defeat::~Defeat() = default;

// Linux XP2 RVA 0x231b660
void Defeat::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c8c0
const char* Defeat::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
