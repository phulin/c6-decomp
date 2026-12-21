#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x203b950
uint32 GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x203be90
uint32 GameCore::Definition::GreatWorkObjectType::GetTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}

// Linux XP2 RVA 0x2239030
void GameCore::Definition::GreatWorkObjectType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2239040
void GameCore::Definition::GreatWorkObjectType::SetValue(int32 value) {
    this->m_Value = value;
}

// Linux XP2 RVA 0x2287770
int32 GameCore::Definition::GreatWorkObjectType::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22da9d0
void GameCore::Definition::GreatWorkObjectType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2c60410
uint32 GameCore::Definition::GreatWorkObjectType::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x203b900
const GameCore::Definition::PseudoYield * GreatWorkObjectType::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x20e2c40
const char * GreatWorkObjectType::GetTypeName() const { return m_GreatWorkObjectType.c_str(); }

// Linux XP2 RVA 0x21fda60
void GreatWorkObjectType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fdaa0
void GreatWorkObjectType::SetIconString(const char * iconString) {
    if (iconString) {
        m_IconString = iconString;
    } else {
        m_IconString.Empty();
    }
}

// Linux XP2 RVA 0x21fdac0
void GreatWorkObjectType::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21fdae0
void GreatWorkObjectType::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) {
        m_PseudoYieldType = pseudoYieldType;
    } else {
        m_PseudoYieldType.Empty();
    }
}

// Linux XP2 RVA 0x22968f0
void GreatWorkObjectType::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

// Linux XP2 RVA 0x231c890
void GreatWorkObjectType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29d3e60
const char * GreatWorkObjectType::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x29d3e70
const char * GreatWorkObjectType::GetIconString() const { return m_IconString.c_str(); }

// Linux XP2 RVA 0x2c603d0
const char * GreatWorkObjectType::GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }

// Linux XP2 RVA 0x2238f90
GreatWorkObjectType::GreatWorkObjectType() = default;

// Linux XP2 RVA 0x227ced0
// Linux XP2 RVA 0x227cf20
GreatWorkObjectType::~GreatWorkObjectType() = default;

// Linux XP2 RVA 0x2b627e0
const BuildingReferenceCollection & GreatWorkObjectType::GetBuildingCollection() const {
    return m_BuildingCollection;
}

// Linux XP2 RVA 0x22968c0
void GreatWorkObjectType::SetBuildingCollection(BuildingReferenceCollection && buildingCollection) {
    m_BuildingCollection = std::move(buildingCollection);
}

} // namespace GameCore::Definition
