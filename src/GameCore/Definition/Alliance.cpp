#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8dd0
void Alliance::SetAllianceType(const char* allianceType) {
    if (allianceType) m_AllianceType = allianceType;
    else m_AllianceType.reset();
    m_AllianceTypeHash = allianceType ? GameCore::Utilities::MakeHash(allianceType) : 0;
}

// Linux XP2 RVA 0x21e8e50
void Alliance::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e8e70
void Alliance::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2221860
Alliance::Alliance() = default;

// Linux XP2 RVA 0x2278570
// Linux XP2 RVA 0x22785b0
Alliance::~Alliance() = default;

// Linux XP2 RVA 0x231ab90
void Alliance::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c0b0
const char* Alliance::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
