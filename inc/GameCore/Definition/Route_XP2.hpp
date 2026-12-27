#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route; }
namespace GameCore::Definition { class Technology; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Route_XP2();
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
