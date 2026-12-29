#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class BuildingReplace final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivUniqueBuildingTypeHash;
    ::String::Basic m_CivUniqueBuildingType;
    ::String::Basic m_ReplacesBuildingType;
    const GameCore::Definition::Building * m_BaseBuildingReference;
    const GameCore::Definition::Building * m_ReplacementBuildingReference;
public:
    // XP2 declaration 0x2226c40
    BuildingReplace() = default;
    // XP2 declaration 0x2279450
    // XP2 declaration 0x2279480
    BuildingReplace(const GameCore::Definition::BuildingReplace &);
    BuildingReplace(GameCore::Definition::BuildingReplace &&);
    GameCore::Definition::BuildingReplace & operator=(const GameCore::Definition::BuildingReplace &);
    GameCore::Definition::BuildingReplace & operator=(GameCore::Definition::BuildingReplace &&);
    // XP2 declaration 0x2285940
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2226ca0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a5be20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b4850
    void SetCollectionIndex(uint32 index);
    const char * GetCivUniqueBuildingType() const;
    // XP2 declaration 0x2939400
    uint32 GetCivUniqueBuildingTypeHash() const;
    // XP2 declaration 0x21ed920
    void SetCivUniqueBuildingType(const char * civUniqueBuildingType);
    const char * GetReplacesBuildingType() const;
    // XP2 declaration 0x21ed960
    void SetReplacesBuildingType(const char * replacesBuildingType);
    // XP2 declaration 0x26ac200
    const GameCore::Definition::Building * GetBaseBuildingReference() const;
    // XP2 declaration 0x2287540
    void SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference);
    // XP2 declaration 0x26ac1e0
    const GameCore::Definition::Building * GetReplacementBuildingReference() const;
    // XP2 declaration 0x2287570
    void SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference);
    // XP2 declaration 0x231b170
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BuildingReplace; }

namespace GameCore::Definition {

class BuildingReplaceCollectionBuilder {
public:
    // XP2 declaration 0x21ed980
    static GameCore::Definition::BuildingReplace * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eda20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eda30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::BuildingReplace::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BuildingReplace::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BuildingReplace::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BuildingReplace::GetCivUniqueBuildingTypeHash() const {
    return m_CivUniqueBuildingTypeHash;
}

namespace GameCore::Definition {
inline void BuildingReplace::SetBaseBuildingReference(const GameCore::Definition::Building * baseBuildingReference) { m_BaseBuildingReference = baseBuildingReference; }
}
namespace GameCore::Definition {
inline void BuildingReplace::SetReplacementBuildingReference(const GameCore::Definition::Building * replacementBuildingReference) { m_ReplacementBuildingReference = replacementBuildingReference; }
}
namespace GameCore::Definition {
inline void BuildingReplace::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * BuildingReplace::GetReplacementBuildingReference() const { return m_ReplacementBuildingReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a5be20
inline uint32 BuildingReplace::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x26ac200
inline const Building * BuildingReplace::GetBaseBuildingReference() const { return m_BaseBuildingReference; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21eda40
void ResolveReferences_BuildingReplaceBaseBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & buildingReplace, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21eda50
void ResolveReferences_BuildingReplaceReplacementBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingReplaceCollection & buildingReplace, const GameCore::Definition::BuildingCollection & buildingDefinitions);

} // namespace GameCore::Definition
