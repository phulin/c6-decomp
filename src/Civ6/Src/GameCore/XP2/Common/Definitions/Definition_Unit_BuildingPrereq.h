#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Unit_BuildingPrereq final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_NumSupported;
    ::String::Basic m_PrereqBuilding;
    ::String::Basic m_Unit;
    const GameCore::Definition::Building * m_PrereqBuildingReference;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x2276fb0
    Unit_BuildingPrereq() = default;
    // XP2 declaration 0x2281a90
    // XP2 declaration 0x2281ac0
    Unit_BuildingPrereq(const GameCore::Definition::Unit_BuildingPrereq &);
    Unit_BuildingPrereq(GameCore::Definition::Unit_BuildingPrereq &&);
    GameCore::Definition::Unit_BuildingPrereq & operator=(const GameCore::Definition::Unit_BuildingPrereq &);
    GameCore::Definition::Unit_BuildingPrereq & operator=(GameCore::Definition::Unit_BuildingPrereq &&);
    // XP2 declaration 0x2325770
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2277010
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230fed0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2869270
    int32 GetNumSupported() const;
    // XP2 declaration 0x2277020
    void SetNumSupported(int32 numSupported);
    const char * GetPrereqBuilding() const;
    // XP2 declaration 0x221e370
    void SetPrereqBuilding(const char * prereqBuilding);
    const char * GetUnit() const;
    // XP2 declaration 0x221e390
    void SetUnit(const char * unit);
    // XP2 declaration 0x2869280
    const GameCore::Definition::Building * GetPrereqBuildingReference() const;
    // XP2 declaration 0x2325790
    void SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference);
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x23257c0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231ecf0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit_BuildingPrereq; }

namespace GameCore::Definition {

class Unit_BuildingPrereqCollectionBuilder {
public:
    // XP2 declaration 0x221e3b0
    static GameCore::Definition::Unit_BuildingPrereq * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221e470
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221e480
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
inline void GameCore::Definition::Unit_BuildingPrereq::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_BuildingPrereq::SetNumSupported(int32 numSupported) {
    this->m_NumSupported = numSupported;
}
inline void GameCore::Definition::Unit_BuildingPrereq::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Unit_BuildingPrereq::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::Unit_BuildingPrereq::GetNumSupported() const {
    return m_NumSupported;
}

namespace GameCore::Definition {
inline void Unit_BuildingPrereq::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) { m_PrereqBuildingReference = prereqBuildingReference; }
}
namespace GameCore::Definition {
inline void Unit_BuildingPrereq::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Unit_BuildingPrereq::GetPrereqBuildingReference() const { return m_PrereqBuildingReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211f80
void ResolveReferences_Unit_BuildingPrereqPrereqBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & unit_BuildingPrereq, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x2211f90
void ResolveReferences_Unit_BuildingPrereqUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Unit_BuildingPrereqCollection & unit_BuildingPrereq, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
