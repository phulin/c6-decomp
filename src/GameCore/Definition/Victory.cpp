#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ec10
void Victory::SetBlurb(const char* blurb) {
    m_Blurb = blurb ? blurb : "";
}

// Linux XP2 RVA 0x221ec30
void Victory::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221ec90
void Victory::SetIcon(const char* icon) {
    if (icon) m_Icon = icon;
    else m_Icon.reset();
}

// Linux XP2 RVA 0x221ecf0
void Victory::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221ed10
void Victory::SetRequirementSetId(const char* requirementSetId) {
    m_RequirementSetId = requirementSetId ? requirementSetId : "";
}

// Linux XP2 RVA 0x221ed30
void Victory::SetVictoryType(const char* victoryType) {
    m_VictoryType = victoryType ? victoryType : "";
    m_VictoryTypeHash = victoryType ? GameCore::Utilities::MakeHash(victoryType) : 0;
}

// Linux XP2 RVA 0x2277620
Victory::Victory() = default;

// Linux XP2 RVA 0x2281c30
// Linux XP2 RVA 0x2281c90
Victory::~Victory() = default;

// Linux XP2 RVA 0x231f260
void Victory::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2907470
const char* Victory::GetVictoryType() const {
    return m_VictoryType.c_str();
}

// Linux XP2 RVA 0x295c900
const char* Victory::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
