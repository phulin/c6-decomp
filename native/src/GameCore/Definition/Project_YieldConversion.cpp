#include "String/BasicT.inl"
#include "GameCore/Definition/Project_YieldConversion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x2243e50
void GameCore::Definition::Project_YieldConversion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2243e60
void GameCore::Definition::Project_YieldConversion::SetPercentOfProductionRate(int32 percentOfProductionRate) {
    this->m_PercentOfProductionRate = percentOfProductionRate;
}

// Linux XP2 RVA 0x229b4f0
int32 GameCore::Definition::Project_YieldConversion::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f3ab0
void GameCore::Definition::Project_YieldConversion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x285f790
int32 GameCore::Definition::Project_YieldConversion::GetPercentOfProductionRate() const {
    return m_PercentOfProductionRate;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207400
void Project_YieldConversion::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x2207420
void Project_YieldConversion::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
    } else {
        m_YieldType.Empty();
    }
}

// Linux XP2 RVA 0x229be60
void Project_YieldConversion::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }

// Linux XP2 RVA 0x229be90
void Project_YieldConversion::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231d6c0
void Project_YieldConversion::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x285f780
const GameCore::Definition::Yield * Project_YieldConversion::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2243df0
Project_YieldConversion::Project_YieldConversion() = default;

// Linux XP2 RVA 0x227ef00
// Linux XP2 RVA 0x227ef30
Project_YieldConversion::~Project_YieldConversion() = default;

} // namespace GameCore::Definition
