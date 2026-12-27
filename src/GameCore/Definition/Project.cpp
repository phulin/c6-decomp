#include "GameCore/Definition/ProjectTypeHash.inl"
#include "GameCore/Definition/ProjectSpaceRace.inl"
#include "GameCore/Definition/ProjectDistrict.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Project.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Power.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "au/GameCore/Definition/Project.cpp.h"



















namespace GameCore::Definition {





// Linux XP2 RVA 0x227eac0
// Linux XP2 RVA 0x227eba0
Project::~Project() = default;



// Linux XP2 RVA 0x2205d80
void Project::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = ::String::Basic(advisorType);
    else m_AdvisorType.Clear();
}





// Linux XP2 RVA 0x2205de0
void Project::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) m_CostProgressionModel = costProgressionModel;
    else m_CostProgressionModel.Empty();
    m_CostProgressionModelHash = costProgressionModel ? GameCore::Utilities::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x2205e20
void Project::SetDescription(const char * description) {
    if (description) m_Description = ::String::Basic(description);
    else m_Description.Clear();
}













// Linux XP2 RVA 0x2205ea0
void Project::SetPopupText(const char * popupText) {
    if (popupText) m_PopupText = ::String::Basic(popupText);
    else m_PopupText.Clear();
}

// Linux XP2 RVA 0x2205f00
void Project::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2205f70
void Project::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = ::String::Basic(prereqDistrict);
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x2205fe0
void Project::SetPrereqResource(const char * prereqResource) {
    if (prereqResource) m_PrereqResource = ::String::Basic(prereqResource);
    else m_PrereqResource.Clear();
}

// Linux XP2 RVA 0x2206050
void Project::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}



// Linux XP2 RVA 0x22060c0
void Project::SetProjectType(const char * projectType) {
    if (projectType) m_ProjectType = projectType;
    else m_ProjectType.Empty();
    m_ProjectTypeHash = projectType ? GameCore::Utilities::MakeHash(projectType) : 0;
}













// Linux XP2 RVA 0x2206190
void Project::SetVisualBuildingType(const char * visualBuildingType) {
    if (visualBuildingType) m_VisualBuildingType = ::String::Basic(visualBuildingType);
    else m_VisualBuildingType.Clear();
}









































} // namespace GameCore::Definition
