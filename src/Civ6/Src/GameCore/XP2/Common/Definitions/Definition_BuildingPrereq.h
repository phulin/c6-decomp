#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class BuildingPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Building;
    ::String::Basic m_PrereqBuilding;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Building * m_PrereqBuildingReference;
public:
    // XP2 declaration 0x22269d0
    BuildingPrereq() = default;
    // XP2 declaration 0x2279400
    // XP2 declaration 0x2279430
    BuildingPrereq(const GameCore::Definition::BuildingPrereq &);
    BuildingPrereq(GameCore::Definition::BuildingPrereq &&);
    GameCore::Definition::BuildingPrereq & operator=(const GameCore::Definition::BuildingPrereq &);
    GameCore::Definition::BuildingPrereq & operator=(GameCore::Definition::BuildingPrereq &&);
    // XP2 declaration 0x22874a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2226a30
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b4550
    void SetCollectionIndex(uint32 index);
    const char * GetBuilding() const;
    // XP2 declaration 0x21ed800
    void SetBuilding(const char * building);
    const char * GetPrereqBuilding() const;
    // XP2 declaration 0x21ed820
    void SetPrereqBuilding(const char * prereqBuilding);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x22874c0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    const GameCore::Definition::Building * GetPrereqBuildingReference() const;
    // XP2 declaration 0x22874f0
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    // XP2 declaration 0x231b160
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BuildingPrereq; }

namespace GameCore::Definition {

class BuildingPrereqCollectionBuilder {
public:
    // XP2 declaration 0x21ed840
    static GameCore::Definition::BuildingPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ed8e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ed8f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::BuildingPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BuildingPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetBuilding(const char * building) {
    if (building) {
        m_Building = building;
    } else {
        m_Building.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    if (prereqBuilding) {
        m_PrereqBuilding = prereqBuilding;
    } else {
        m_PrereqBuilding.Empty();
    }
}
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }
}
namespace GameCore::Definition {
inline void BuildingPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * BuildingPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingPrereqs";
}
}
namespace GameCore::Definition {
inline const char * BuildingPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Building, PrereqBuilding FROM BuildingPrereqs ORDER BY rowid";
}
}
