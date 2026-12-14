#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Route : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2216840
    void SetDescription(const char * description);
    // XP2 declaration 0x2216860
    void SetName(const char * name);
    // XP2 declaration 0x2216880
    void SetPrereqEra(const char * prereqEra);
    // XP2 declaration 0x22168e0
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x226d110
    Route();
    // XP2 declaration 0x226d1b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226d1c0
    void SetMovementCost(float movementCost);
    // XP2 declaration 0x226d1d0
    void SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile);
    // XP2 declaration 0x226d1e0
    void SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent);
    // XP2 declaration 0x226d1f0
    void SetPlacementValue(int32_t placementValue);
    // XP2 declaration 0x226d200
    void SetIsSupportsBridges(bool supportsBridges);
    // XP2 declaration 0x227ffe0
    // XP2 declaration 0x2280030
    virtual ~Route();
    // XP2 declaration 0x2300a70
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e0a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x23205f0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320610
    void SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference);
    // XP2 declaration 0x2320900
    void SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
    // XP2 declaration 0x295bdd0
    const char * GetName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_RouteTypeHash;  // 0x18
    int32_t m_PlacementValue;  // 0x1c
    float m_MovementCost;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_Name;  // 0x30
    String::Basic m_RouteType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqEra;  // 0x40
    bool m_PlacementRequiresOwnedTile;  // 0x50
    bool m_PlacementRequiresRoutePresent;  // 0x50
    bool m_SupportsBridges;  // 0x50
    const GameCore::Definition::Era * m_PrereqEraReference;  // 0x58
    GameCore::Definition::Route_ValidBuildUnitReferenceCollection m_ValidBuildUnits;  // 0x60
};

} // namespace xp2::GameCore::Definition
