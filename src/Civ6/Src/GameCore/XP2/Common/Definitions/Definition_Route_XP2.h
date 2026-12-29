#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Route_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RouteTypeHash;
    int32 m_BuildWithUnitChargeCost;
    ::String::Basic m_RouteType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    bool m_BuildOnlyWithUnit : 1;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Route * m_RouteReference;
public:
    // XP2 declaration 0x226d930
    Route_XP2() = default;
    // XP2 declaration 0x2280120
    // XP2 declaration 0x2280150
    Route_XP2(const GameCore::Definition::Route_XP2 &);
    Route_XP2(GameCore::Definition::Route_XP2 &&);
    GameCore::Definition::Route_XP2 & operator=(const GameCore::Definition::Route_XP2 &);
    GameCore::Definition::Route_XP2 & operator=(GameCore::Definition::Route_XP2 &&);
    // XP2 declaration 0x2320ad0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226d990
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2189e60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23018a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2301dd0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e190
    const char * GetTypeName() const;
    // XP2 declaration 0x2bceae0
    bool IsBuildOnlyWithUnit() const;
    // XP2 declaration 0x226d9a0
    void SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit);
    // XP2 declaration 0x2dc5d40
    int32 GetBuildWithUnitChargeCost() const;
    // XP2 declaration 0x226d9b0
    void SetBuildWithUnitChargeCost(int32 buildWithUnitChargeCost);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2216d00
    void SetPrereqTech(const char * prereqTech);
    const char * GetRouteType() const;
    uint32 GetRouteTypeHash() const;
    // XP2 declaration 0x2216d60
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x2189e50
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2320af0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    const GameCore::Definition::Route * GetRouteReference() const;
    // XP2 declaration 0x2320b20
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x231e160
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route_XP2; }

namespace GameCore::Definition {

class Route_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2216da0
    static GameCore::Definition::Route_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ea0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216eb0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
namespace GameCore::Definition {
inline void Route_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline int32 Route_XP2::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline uint32 Route_XP2::GetCollectionIndex() const {
    return m_CollectionIndex;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Route_XP2::GetTypeHash() const {
    return m_RouteTypeHash;
}
}
namespace GameCore::Definition {
inline bool Route_XP2::IsBuildOnlyWithUnit() const {
    return m_BuildOnlyWithUnit;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit) {
    m_BuildOnlyWithUnit = buildOnlyWithUnit;
}
}
namespace GameCore::Definition {
inline int32 Route_XP2::GetBuildWithUnitChargeCost() const {
    return m_BuildWithUnitChargeCost;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetBuildWithUnitChargeCost(int32 buildWithUnitChargeCost) {
    m_BuildWithUnitChargeCost = buildWithUnitChargeCost;
}
}

namespace GameCore::Definition {
inline const Technology * Route_XP2::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetPrereqTechReference(const Technology * prereqTechReference) {
    m_PrereqTechReference = prereqTechReference;
}
}
namespace GameCore::Definition {
inline void Route_XP2::SetRouteReference(const Route * routeReference) {
    m_RouteReference = routeReference;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e190
inline const char * Route_XP2::GetTypeName() const {
    return m_RouteType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211a70
void ResolveReferences_Route_XP2PrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & route_XP2, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2211a80
void ResolveReferences_Route_XP2RouteReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Route_XP2Collection & route_XP2, const GameCore::Definition::RouteCollection & routeDefinitions);

} // namespace GameCore::Definition
