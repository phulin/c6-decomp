#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BuildingCondition final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    ::String::Basic m_BuildingType;
    bool m_UnlocksFromEffect : 1;
    const GameCore::Definition::Building * m_BuildingReference;
public:
    // XP2 declaration 0x2226870
    BuildingCondition() = default;
    // XP2 declaration 0x22793b0
    // XP2 declaration 0x22793e0
    BuildingCondition(const GameCore::Definition::BuildingCondition &);
    BuildingCondition(GameCore::Definition::BuildingCondition &&);
    GameCore::Definition::BuildingCondition & operator=(const GameCore::Definition::BuildingCondition &);
    GameCore::Definition::BuildingCondition & operator=(GameCore::Definition::BuildingCondition &&);
    // XP2 declaration 0x2287440
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22268b0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b3d40
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b4270
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b150
    const char * GetTypeName() const;
    const char * GetBuildingType() const;
    // XP2 declaration 0x2a5d240
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ed6f0
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2a5d250
    bool IsUnlocksFromEffect() const;
    // XP2 declaration 0x22268c0
    void SetIsUnlocksFromEffect(bool unlocksFromEffect);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287460
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x231b120
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BuildingCondition; }

namespace GameCore::Definition {

class BuildingConditionCollectionBuilder {
public:
    // XP2 declaration 0x21ed730
    static GameCore::Definition::BuildingCondition * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed7e0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2a5d240
inline uint32 BuildingCondition::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}

// Linux XP2 RVA 0x2a5d250
inline bool BuildingCondition::IsUnlocksFromEffect() const {
    return m_UnlocksFromEffect;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::BuildingCondition::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BuildingCondition::SetIsUnlocksFromEffect(bool unlocksFromEffect) {
    this->m_UnlocksFromEffect = unlocksFromEffect;
}
inline int32 GameCore::Definition::BuildingCondition::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BuildingCondition::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BuildingCondition::GetTypeHash() const {
    return m_BuildingTypeHash;
}

namespace GameCore::Definition {
inline void BuildingCondition::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void BuildingCondition::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b150
inline const char * BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ed7f0
void ResolveReferences_BuildingConditionBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingConditionCollection & buildingCondition, const GameCore::Definition::BuildingCollection & buildingDefinitions);

} // namespace GameCore::Definition
