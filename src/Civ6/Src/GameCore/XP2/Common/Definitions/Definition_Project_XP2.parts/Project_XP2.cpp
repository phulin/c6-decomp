#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.parts/ProjectBuilding.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207020
void Project_XP2::SetCreateBuilding(const char * createBuilding) {
    if (createBuilding) {
        m_CreateBuilding = createBuilding;
        m_CreateBuildingHash = GameCore::Utilities::MakeHash(createBuilding);
    } else {
        m_CreateBuilding.Clear();
        m_CreateBuildingHash = 0;
    }
}

// Linux XP2 RVA 0x22070e0
void Project_XP2::SetRequiredBuilding(const char * requiredBuilding) {
    if (requiredBuilding) {
        m_RequiredBuilding = requiredBuilding;
        m_RequiredBuildingHash = GameCore::Utilities::MakeHash(requiredBuilding);
    } else {
        m_RequiredBuilding.Clear();
        m_RequiredBuildingHash = 0;
    }
}

// Linux XP2 RVA 0x231d6b0
const char * Project_XP2::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
