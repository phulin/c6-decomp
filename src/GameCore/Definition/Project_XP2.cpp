#include "GameCore/Definition/ProjectBuilding.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Project_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_XP2.cpp.h"





















namespace GameCore::Definition {



// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char * createBuilding) {
    if (createBuilding) m_CreateBuilding = createBuilding;
    else m_CreateBuilding.Clear();
    m_CreateBuildingHash = createBuilding ? GameCore::Utilities::MakeHash(createBuilding) : 0;
}

// Linux XP2 RVA 0x22070a0
void Project_XP2::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) m_RequiredBuilding = requiredBuilding;
    else m_RequiredBuilding.Clear();
    m_RequiredBuildingHash = requiredBuilding ? GameCore::Utilities::MakeHash(requiredBuilding) : 0;
}







// Linux XP2 RVA 0x231d6b0
const char * Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}



// Linux XP2 RVA 0x227ee60
// Linux XP2 RVA 0x227eeb0
Project_XP2::~Project_XP2() = default;















} // namespace GameCore::Definition
