#include "GameCore/Definition/Project_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6190
const char* Project_XP2::GetCreateBuilding() const {
    return m_CreateBuilding ? m_CreateBuilding->c_str() : nullptr;
}

// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char* createBuilding) {
    if (createBuilding) m_CreateBuilding = createBuilding;
    else m_CreateBuilding.reset();
    m_CreateBuildingHash = createBuilding ? GameCore::Utilities::MakeHash(createBuilding) : 0;
}

// Linux XP2 RVA 0x22070a0
void Project_XP2::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char* requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = requiredBuilding;
    else m_RequiredBuilding.reset();
    m_RequiredBuildingHash = requiredBuilding ? GameCore::Utilities::MakeHash(requiredBuilding) : 0;
}

// Linux XP2 RVA 0x2243880
Project_XP2::Project_XP2() = default;

// Linux XP2 RVA 0x227ee60
// Linux XP2 RVA 0x227eeb0
Project_XP2::~Project_XP2() = default;

// Linux XP2 RVA 0x231d680
void Project_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231d6b0
const char* Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
