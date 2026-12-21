#include "String/BasicT.inl"
#include "GameCore/Definition/BuildingReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2226ca0
void GameCore::Definition::BuildingReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2285940
int32 GameCore::Definition::BuildingReplace::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22b4850
void GameCore::Definition::BuildingReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2939400
uint32 GameCore::Definition::BuildingReplace::GetCivUniqueBuildingTypeHash() const {
    return m_CivUniqueBuildingTypeHash;
}

// Linux XP2 RVA 0x2a5be20
uint32 GameCore::Definition::BuildingReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char * civUniqueBuildingType) {
    if (civUniqueBuildingType) {
        m_CivUniqueBuildingType = civUniqueBuildingType;
        m_CivUniqueBuildingTypeHash = GameCore::Utilities::MakeHash(civUniqueBuildingType);
    } else {
        m_CivUniqueBuildingType.Empty();
        m_CivUniqueBuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ed960
void BuildingReplace::SetReplacesBuildingType(const char * replacesBuildingType) {
    if (replacesBuildingType) {
        m_ReplacesBuildingType = replacesBuildingType;
    } else {
        m_ReplacesBuildingType.Empty();
    }
}

// Linux XP2 RVA 0x2287540
void BuildingReplace::SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference) { m_BaseBuildingReference = baseBuildingReference; }

// Linux XP2 RVA 0x2287570
void BuildingReplace::SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference) { m_ReplacementBuildingReference = replacementBuildingReference; }

// Linux XP2 RVA 0x231b170
void BuildingReplace::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x26ac1e0
const GameCore::Definition::Building * BuildingReplace::GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }

// Linux XP2 RVA 0x26ac200
const GameCore::Definition::Building * BuildingReplace::GetBaseBuildingReference() const { return m_BaseBuildingReference; }

// Linux XP2 RVA 0x2226c40
BuildingReplace::BuildingReplace() = default;

// Linux XP2 RVA 0x2279450
// Linux XP2 RVA 0x2279480
BuildingReplace::~BuildingReplace() = default;

} // namespace GameCore::Definition
