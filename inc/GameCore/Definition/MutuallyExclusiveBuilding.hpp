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
    virtual ~MutuallyExclusiveBuilding();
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
