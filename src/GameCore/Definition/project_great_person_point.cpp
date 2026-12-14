#include "GameCore/Definition/project_great_person_point.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22069a0
void Project_GreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x22069c0
void Project_GreatPersonPoint::SetPointProgressionModel(const char* pointProgressionModel) {
    m_PointProgressionModel = pointProgressionModel ? pointProgressionModel : "";
    m_PointProgressionModelHash = pointProgressionModel ? c6::initialization::MakeHash(pointProgressionModel) : 0;
}

// Linux XP2 RVA 0x2206a00
void Project_GreatPersonPoint::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
}

// Linux XP2 RVA 0x2243250
Project_GreatPersonPoint::Project_GreatPersonPoint() = default;

// Linux XP2 RVA 0x227ecf0
// Linux XP2 RVA 0x227ed30
Project_GreatPersonPoint::~Project_GreatPersonPoint() = default;

// Linux XP2 RVA 0x231d5a0
void Project_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
