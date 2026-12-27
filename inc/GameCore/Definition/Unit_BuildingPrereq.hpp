#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Unit; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Unit_BuildingPrereq();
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
