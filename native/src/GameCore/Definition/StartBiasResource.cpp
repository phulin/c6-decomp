#include "String/BasicT.inl"
#include "GameCore/Definition/StartBiasResource.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x226e7f0
void GameCore::Definition::StartBiasResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x226e800
void GameCore::Definition::StartBiasResource::SetTier(int32 tier) {
    this->m_Tier = tier;
}

// Linux XP2 RVA 0x228a5a0
int32 GameCore::Definition::StartBiasResource::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x23057a0
void GameCore::Definition::StartBiasResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217d40
void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2217d80
void StartBiasResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}

// Linux XP2 RVA 0x231e480
void StartBiasResource::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2320ff0
void StartBiasResource::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }

// Linux XP2 RVA 0x2321020
void StartBiasResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }

// Linux XP2 RVA 0x226e790
StartBiasResource::StartBiasResource() = default;

// Linux XP2 RVA 0x22804a0
// Linux XP2 RVA 0x22804d0
StartBiasResource::~StartBiasResource() = default;

} // namespace GameCore::Definition
