#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2215e20
void Resource_Harvest::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2215e40
void Resource_Harvest::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x226c960
Resource_Harvest::Resource_Harvest() = default;

// Linux XP2 RVA 0x227fe40
// Linux XP2 RVA 0x227fe80
Resource_Harvest::~Resource_Harvest() = default;

// Linux XP2 RVA 0x231dec0
void Resource_Harvest::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
