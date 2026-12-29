#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class MutuallyExclusiveBuilding final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Building;
    ::String::Basic m_MutuallyExclusiveBuilding;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Building * m_MutuallyExclusiveBuildingReference;
public:
    // XP2 declaration 0x223f4f0
    MutuallyExclusiveBuilding() = default;
    // XP2 declaration 0x227e180
    // XP2 declaration 0x227e1b0
    MutuallyExclusiveBuilding(const GameCore::Definition::MutuallyExclusiveBuilding &);
    MutuallyExclusiveBuilding(GameCore::Definition::MutuallyExclusiveBuilding &&);
    GameCore::Definition::MutuallyExclusiveBuilding & operator=(const GameCore::Definition::MutuallyExclusiveBuilding &);
    GameCore::Definition::MutuallyExclusiveBuilding & operator=(GameCore::Definition::MutuallyExclusiveBuilding &&);
    // XP2 declaration 0x22854d0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223f550
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8830
    void SetCollectionIndex(uint32 index);
    const char * GetBuilding() const;
    // XP2 declaration 0x2203500
    void SetBuilding(const char * building);
    const char * GetMutuallyExclusiveBuilding() const;
    // XP2 declaration 0x2203520
    void SetMutuallyExclusiveBuilding(const char * mutuallyExclusiveBuilding);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2299e30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x1fe5320
    const GameCore::Definition::Building * GetMutuallyExclusiveBuildingReference() const;
    // XP2 declaration 0x2299e60
    void SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference);
    // XP2 declaration 0x231d0d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MutuallyExclusiveBuilding; }

namespace GameCore::Definition {

class MutuallyExclusiveBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2203540
    static GameCore::Definition::MutuallyExclusiveBuilding * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22035e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22035f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::MutuallyExclusiveBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::MutuallyExclusiveBuilding::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::MutuallyExclusiveBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::SetMutuallyExclusiveBuildingReference(const GameCore::Definition::Building * mutuallyExclusiveBuildingReference) { m_MutuallyExclusiveBuildingReference = mutuallyExclusiveBuildingReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fe5320
inline const GameCore::Definition::Building * MutuallyExclusiveBuilding::GetMutuallyExclusiveBuildingReference() const { return m_MutuallyExclusiveBuildingReference; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2203600
void ResolveReferences_MutuallyExclusiveBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & mutuallyExclusiveBuilding, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x2203610
void ResolveReferences_MutuallyExclusiveBuildingMutuallyExclusiveBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveBuildingCollection & mutuallyExclusiveBuilding, const GameCore::Definition::BuildingCollection & buildingDefinitions);

} // namespace GameCore::Definition
