#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class RandomEvent_PillagedBuilding final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    uint32 m_RandomEventTypeHash;
    ::String::Basic m_BuildingType;
    ::String::Basic m_RandomEventType;
public:
    // XP2 declaration 0x2245fd0
    RandomEvent_PillagedBuilding() = default;
    // XP2 declaration 0x227f780
    // XP2 declaration 0x227f7b0
    virtual ~RandomEvent_PillagedBuilding();
    RandomEvent_PillagedBuilding(const GameCore::Definition::RandomEvent_PillagedBuilding &);
    RandomEvent_PillagedBuilding(GameCore::Definition::RandomEvent_PillagedBuilding &&);
    GameCore::Definition::RandomEvent_PillagedBuilding & operator=(const GameCore::Definition::RandomEvent_PillagedBuilding &);
    GameCore::Definition::RandomEvent_PillagedBuilding & operator=(GameCore::Definition::RandomEvent_PillagedBuilding &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2246030
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fa240
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x2a13910
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x22097c0
    void SetBuildingType(const char * buildingType);
    const char * GetRandomEventType() const;
    // XP2 declaration 0x2a13920
    uint32 GetRandomEventTypeHash() const;
    // XP2 declaration 0x2209800
    void SetRandomEventType(const char * randomEventType);
    // XP2 declaration 0x231db40
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
