#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d6800
int32 GameCore::Definition::Resource_Harvest::GetAmount() const {
    return m_Amount;
}

// Linux XP2 RVA 0x226c9e0
void GameCore::Definition::Resource_Harvest::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226c9f0
void GameCore::Definition::Resource_Harvest::SetAmount(int32 amount) {
    this->m_Amount = amount;
}

// Linux XP2 RVA 0x22fe7f0
void GameCore::Definition::Resource_Harvest::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x231f910
int32 GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2bcd370
uint32 GameCore::Definition::Resource_Harvest::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d6810
const GameCore::Definition::Yield * Resource_Harvest::GetYieldReference() const { return m_YieldReference; }

// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2215e20
void Resource_Harvest::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x2215e40
void Resource_Harvest::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231dec0
void Resource_Harvest::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2320540
void Resource_Harvest::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x2320570
void Resource_Harvest::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x26d1530
const GameCore::Definition::Technology * Resource_Harvest::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x226c960
Resource_Harvest::Resource_Harvest() = default;

// Linux XP2 RVA 0x227fe40
// Linux XP2 RVA 0x227fe80
Resource_Harvest::~Resource_Harvest() = default;

} // namespace GameCore::Definition
