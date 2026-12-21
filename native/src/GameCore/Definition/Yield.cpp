#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/Yield.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fe51e0
uint32 GameCore::Definition::Yield::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1ff73b0
uint32 GameCore::Definition::Yield::GetTypeHash() const {
    return m_YieldTypeHash;
}

// Linux XP2 RVA 0x206f3a0
float GameCore::Definition::Yield::GetDefaultValue() const {
    return m_DefaultValue;
}

// Linux XP2 RVA 0x2110120
int32 GameCore::Definition::Yield::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2277b20
void GameCore::Definition::Yield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2277b30
void GameCore::Definition::Yield::SetDefaultValue(float defaultValue) {
    this->m_DefaultValue = defaultValue;
}

// Linux XP2 RVA 0x2277b40
void GameCore::Definition::Yield::SetOccupiedCityChange(float occupiedCityChange) {
    this->m_OccupiedCityChange = occupiedCityChange;
}

// Linux XP2 RVA 0x231a190
void GameCore::Definition::Yield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x24295a0
uint32 GameCore::Definition::Yield::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe47c0
const char * Yield::GetYieldType() const { return m_YieldType.c_str(); }

// Linux XP2 RVA 0x20e2bf0
const char * Yield::GetTypeName() const { return m_YieldType.c_str(); }

// Linux XP2 RVA 0x21e3ab0
const char * Yield::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x221f7d0
void Yield::SetIconString(const char * iconString) {
    if (iconString) {
        m_IconString = iconString;
    } else {
        m_IconString.Empty();
    }
}

// Linux XP2 RVA 0x221f7f0
void Yield::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x221f810
void Yield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231f490
void Yield::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2bcd380
const char * Yield::GetIconString() const { return m_IconString.c_str(); }

// Linux XP2 RVA 0x2277a70
Yield::Yield() = default;

// Linux XP2 RVA 0x2281e60
// Linux XP2 RVA 0x2281ec0
Yield::~Yield() = default;

// Linux XP2 RVA 0x2325830
void Yield::SetFeatureChange_Refs(Feature_YieldChangeReferenceCollection && featureChange_Refs) {
    m_FeatureChange_Refs = std::move(featureChange_Refs);
}

// Linux XP2 RVA 0x2325860
void Yield::SetImprovementChange_Refs(Improvement_BonusYieldChangeReferenceCollection && improvementChange_Refs) {
    m_ImprovementChange_Refs = std::move(improvementChange_Refs);
}

// Linux XP2 RVA 0x2325890
void Yield::SetResourceChange_Refs(Resource_YieldChangeReferenceCollection && resourceChange_Refs) {
    m_ResourceChange_Refs = std::move(resourceChange_Refs);
}

// Linux XP2 RVA 0x2325b70
void Yield::SetTerrainChange_Refs(Terrain_YieldChangeReferenceCollection && terrainChange_Refs) {
    m_TerrainChange_Refs = std::move(terrainChange_Refs);
}

} // namespace GameCore::Definition
