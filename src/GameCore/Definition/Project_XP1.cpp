#include "GameCore/Definition/Project_XP1.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206f00
void Project_XP1::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2243810
Project_XP1::Project_XP1() = default;

// Linux XP2 RVA 0x227ee00
// Linux XP2 RVA 0x227ee30
Project_XP1::~Project_XP1() = default;

// Linux XP2 RVA 0x231d640
void Project_XP1::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d670
const char* Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
