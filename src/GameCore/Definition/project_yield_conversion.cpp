#include "GameCore/Definition/project_yield_conversion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207400
void Project_YieldConversion::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
}

// Linux XP2 RVA 0x2207420
void Project_YieldConversion::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2243df0
Project_YieldConversion::Project_YieldConversion() = default;

// Linux XP2 RVA 0x227ef00
// Linux XP2 RVA 0x227ef30
Project_YieldConversion::~Project_YieldConversion() = default;

// Linux XP2 RVA 0x231d6c0
void Project_YieldConversion::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
