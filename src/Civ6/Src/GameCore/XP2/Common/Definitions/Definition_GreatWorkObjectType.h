#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PseudoYield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class GreatWorkObjectType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkObjectTypeHash;
    int32 m_Value;
    ::String::Basic m_GreatWorkObjectType;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_PseudoYieldType;
    GameCore::Definition::BuildingReferenceCollection m_BuildingCollection;
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;
public:
    // XP2 declaration 0x2238f90
    GreatWorkObjectType() = default;
    // XP2 declaration 0x227ced0
    // XP2 declaration 0x227cf20
    GreatWorkObjectType(const GameCore::Definition::GreatWorkObjectType &);
    GreatWorkObjectType(GameCore::Definition::GreatWorkObjectType &&);
    GameCore::Definition::GreatWorkObjectType & operator=(const GameCore::Definition::GreatWorkObjectType &);
    GameCore::Definition::GreatWorkObjectType & operator=(GameCore::Definition::GreatWorkObjectType &&);
    // XP2 declaration 0x2287770
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239030
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x203b950
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da9d0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203be90
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c40
    const char * GetTypeName() const;
    // XP2 declaration 0x2c603d0
    const char * GetGreatWorkObjectType() const;
    // XP2 declaration 0x2c60410
    uint32 GetGreatWorkObjectTypeHash() const;
    // XP2 declaration 0x21fda60
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    // XP2 declaration 0x29d3e70
    const char * GetIconString() const;
    // XP2 declaration 0x21fdaa0
    void SetIconString(const char * iconString);
    // XP2 declaration 0x29d3e60
    const char * GetName() const;
    // XP2 declaration 0x21fdac0
    void SetName(const char * name);
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x21fdae0
    void SetPseudoYieldType(const char * pseudoYieldType);
    int32 GetValue() const;
    // XP2 declaration 0x2239040
    void SetValue(int32 value);
    // XP2 declaration 0x2b627e0
    const GameCore::Definition::BuildingReferenceCollection & GetBuildingCollection() const;
    // XP2 declaration 0x22968c0
    void SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection);
    // XP2 declaration 0x203b900
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x22968f0
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x231c890
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkObjectType; }

namespace GameCore::Definition {

class GreatWorkObjectTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fdb00
    static GameCore::Definition::GreatWorkObjectType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdc00
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdc10
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x203b950
inline uint32 GreatWorkObjectType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::GreatWorkObjectType::GetTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}
inline void GameCore::Definition::GreatWorkObjectType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWorkObjectType::SetValue(int32 value) {
    this->m_Value = value;
}
inline int32 GameCore::Definition::GreatWorkObjectType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::GreatWorkObjectType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWorkObjectType::GetGreatWorkObjectTypeHash() const {
    return m_GreatWorkObjectTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::PseudoYield * GreatWorkObjectType::GetPseudoYieldReference() const { return m_PseudoYieldReference; }
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetTypeName() const { return m_GreatWorkObjectType.c_str(); }
}

namespace GameCore::Definition {
inline void GreatWorkObjectType::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetIconString() const { return m_IconString.c_str(); }
}
namespace GameCore::Definition {
inline const char * GreatWorkObjectType::GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
}
namespace GameCore::Definition {
inline const BuildingReferenceCollection & GreatWorkObjectType::GetBuildingCollection() const {
    return m_BuildingCollection;
}
}
namespace GameCore::Definition {
inline void GreatWorkObjectType::SetBuildingCollection(BuildingReferenceCollection && buildingCollection) {
    m_BuildingCollection = std::move(buildingCollection);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21fdc20
void ResolveReferences_GreatWorkObjectTypeBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & greatWorkObjectType, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21fdc30
void ResolveReferences_GreatWorkObjectTypePseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GreatWorkObjectTypeCollection & greatWorkObjectType, const GameCore::Definition::PseudoYieldCollection & pseudoYieldDefinitions);

} // namespace GameCore::Definition
