#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class RandomEvent_PillagedBuilding; }

namespace GameCore::Definition {

class RandomEvent_PillagedBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2209840
    static GameCore::Definition::RandomEvent_PillagedBuilding * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22098e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22098f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::RandomEvent_PillagedBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::RandomEvent_PillagedBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedBuilding::GetBuildingTypeHash() const {
    return m_BuildingTypeHash;
}
inline uint32 GameCore::Definition::RandomEvent_PillagedBuilding::GetRandomEventTypeHash() const {
    return m_RandomEventTypeHash;
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedBuilding::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedBuilding::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void RandomEvent_PillagedBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
