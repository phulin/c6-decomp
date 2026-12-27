#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~BuildingPrereq();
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
