#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Building_GreatPersonPoint final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PointsPerTurn;
    ::String::Basic m_BuildingType;
    ::String::Basic m_GreatPersonClassType;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
public:
    // XP2 declaration 0x22270b0
    Building_GreatPersonPoint() = default;
    // XP2 declaration 0x2279540
    // XP2 declaration 0x2279570
    Building_GreatPersonPoint(const GameCore::Definition::Building_GreatPersonPoint &);
    Building_GreatPersonPoint(GameCore::Definition::Building_GreatPersonPoint &&);
    GameCore::Definition::Building_GreatPersonPoint & operator=(const GameCore::Definition::Building_GreatPersonPoint &);
    GameCore::Definition::Building_GreatPersonPoint & operator=(GameCore::Definition::Building_GreatPersonPoint &&);
    // XP2 declaration 0x2284dd0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2227110
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b17d0
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingType() const;
    // XP2 declaration 0x21edcf0
    void SetBuildingType(const char * buildingType);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21edd10
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21d52b0
    int32 GetPointsPerTurn() const;
    // XP2 declaration 0x2227120
    void SetPointsPerTurn(int32 pointsPerTurn);
    // XP2 declaration 0x2b146a0
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x2287610
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x21d52a0
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x22876a0
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x231b010
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building_GreatPersonPoint; }

namespace GameCore::Definition {

class Building_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21edd30
    static GameCore::Definition::Building_GreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eddf0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21ede00
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Building_GreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}
inline void GameCore::Definition::Building_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Building_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}
inline int32 GameCore::Definition::Building_GreatPersonPoint::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Building_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * Building_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
}

namespace GameCore::Definition {
inline void Building_GreatPersonPoint::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void Building_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * Building_GreatPersonPoint::GetBuildingReference() const { return m_BuildingReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21ede10
void ResolveReferences_Building_GreatPersonPointBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatPersonPointCollection & building_GreatPersonPoint, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x21ede20
void ResolveReferences_Building_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_GreatPersonPointCollection & building_GreatPersonPoint, const GameCore::Definition::GreatPersonClassCollection & greatPersonClassDefinitions);

} // namespace GameCore::Definition
