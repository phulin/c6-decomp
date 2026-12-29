#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Building_TourismBomb_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BuildingTypeHash;
    int32 m_TourismBombValue;
    ::String::Basic m_BuildingType;
    const GameCore::Definition::Building * m_BuildingReference;
public:
    // XP2 declaration 0x2227820
    Building_TourismBomb_XP2() = default;
    // XP2 declaration 0x2279680
    // XP2 declaration 0x22796b0
    Building_TourismBomb_XP2(const GameCore::Definition::Building_TourismBomb_XP2 &);
    Building_TourismBomb_XP2(GameCore::Definition::Building_TourismBomb_XP2 &&);
    GameCore::Definition::Building_TourismBomb_XP2 & operator=(const GameCore::Definition::Building_TourismBomb_XP2 &);
    GameCore::Definition::Building_TourismBomb_XP2 & operator=(GameCore::Definition::Building_TourismBomb_XP2 &&);
    // XP2 declaration 0x2287b10
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2227860
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b20f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22b2620
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b070
    const char * GetTypeName() const;
    const char * GetBuildingType() const;
    uint32 GetBuildingTypeHash() const;
    // XP2 declaration 0x21ee260
    void SetBuildingType(const char * buildingType);
    // XP2 declaration 0x2bf3c50
    int32 GetTourismBombValue() const;
    // XP2 declaration 0x2227870
    void SetTourismBombValue(int32 tourismBombValue);
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287b30
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x231b040
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_TourismBomb_XP2; }

namespace GameCore::Definition {

class Building_TourismBomb_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21ee2a0
    static GameCore::Definition::Building_TourismBomb_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21ee340
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ee350
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::Building_TourismBomb_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_TourismBomb_XP2::SetTourismBombValue(int32 tourismBombValue) {
    this->m_TourismBombValue = tourismBombValue;
}
inline int32 GameCore::Definition::Building_TourismBomb_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_TourismBomb_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Building_TourismBomb_XP2::GetTypeHash() const {
    return m_BuildingTypeHash;
}
inline int32 GameCore::Definition::Building_TourismBomb_XP2::GetTourismBombValue() const {
    return m_TourismBombValue;
}

namespace GameCore::Definition {
inline void Building_TourismBomb_XP2::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_TourismBomb_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231b070
inline const char * Building_TourismBomb_XP2::GetTypeName() const {
    return m_BuildingType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ee360
void ResolveReferences_Building_TourismBomb_XP2BuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_TourismBomb_XP2Collection & building_TourismBomb_XP2, const GameCore::Definition::BuildingCollection & buildingDefinitions);

} // namespace GameCore::Definition
