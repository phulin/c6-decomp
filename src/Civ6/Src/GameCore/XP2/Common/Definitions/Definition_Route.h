#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Route final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_RouteTypeHash;
    int32 m_PlacementValue;
    float m_MovementCost;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    ::String::Basic m_RouteType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqEra;
    bool m_PlacementRequiresOwnedTile : 1;
    bool m_PlacementRequiresRoutePresent : 1;
    bool m_SupportsBridges : 1;
    const GameCore::Definition::Era * m_PrereqEraReference;
    GameCore::Definition::Route_ValidBuildUnitReferenceCollection m_ValidBuildUnits;
public:
    // XP2 declaration 0x226d110
    Route() = default;
    // XP2 declaration 0x227ffe0
    // XP2 declaration 0x2280030
    Route(const GameCore::Definition::Route &);
    Route(GameCore::Definition::Route &&);
    GameCore::Definition::Route & operator=(const GameCore::Definition::Route &);
    GameCore::Definition::Route & operator=(GameCore::Definition::Route &&);
    // XP2 declaration 0x23205f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226d1b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x261fb00
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2300a70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2300fa0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e0d0
    const char * GetTypeName() const;
    const char * GetDescription() const;
    // XP2 declaration 0x2216840
    void SetDescription(const char * description);
    // XP2 declaration 0x2b98630
    float GetMovementCost() const;
    // XP2 declaration 0x226d1c0
    void SetMovementCost(float movementCost);
    // XP2 declaration 0x295bdd0
    const char * GetName() const;
    // XP2 declaration 0x2216860
    void SetName(const char * name);
    // XP2 declaration 0x2bcea50
    bool IsPlacementRequiresOwnedTile() const;
    // XP2 declaration 0x226d1d0
    void SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile);
    // XP2 declaration 0x2bcea40
    bool IsPlacementRequiresRoutePresent() const;
    // XP2 declaration 0x226d1e0
    void SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent);
    // XP2 declaration 0x242d630
    int32 GetPlacementValue() const;
    // XP2 declaration 0x226d1f0
    void SetPlacementValue(int32 placementValue);
    const char * GetPrereqEra() const;
    // XP2 declaration 0x2216880
    void SetPrereqEra(const char * prereqEra);
    const char * GetRouteType() const;
    // XP2 declaration 0x2bcead0
    uint32 GetRouteTypeHash() const;
    // XP2 declaration 0x22168e0
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x2bce960
    bool IsSupportsBridges() const;
    // XP2 declaration 0x226d200
    void SetIsSupportsBridges(bool supportsBridges);
    // XP2 declaration 0x2b98620
    const GameCore::Definition::Era * GetPrereqEraReference() const;
    // XP2 declaration 0x2320610
    void SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference);
    const GameCore::Definition::Route_ValidBuildUnitReferenceCollection & GetValidBuildUnits() const;
    // XP2 declaration 0x2320900
    void SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
    // XP2 declaration 0x231e0a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Route; }

namespace GameCore::Definition {

class RouteCollectionBuilder {
public:
    // XP2 declaration 0x2216920
    static GameCore::Definition::Route * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216ac0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216ad0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
