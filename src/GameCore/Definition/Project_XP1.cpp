#include "String/BasicT.inl"
#include "GameCore/Definition/Project_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_XP1.cpp.h"















namespace GameCore::Definition {

// Linux XP2 RVA 0x2206f00
void Project_XP1::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
        m_ProjectTypeHash = GameCore::Utilities::MakeHash(projectType);
    } else {
        m_ProjectType.Empty();
        m_ProjectTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231d670
const char * Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}



} // namespace GameCore::Definition
