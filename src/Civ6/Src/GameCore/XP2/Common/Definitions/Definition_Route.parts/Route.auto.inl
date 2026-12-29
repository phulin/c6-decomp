#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
namespace GameCore::Definition {
inline void Route::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 Route::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void Route::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void Route::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 Route::GetTypeHash() const {
    return m_RouteTypeHash;
}
}
namespace GameCore::Definition {
inline const char * Route::GetTypeName() const {
    return m_RouteType.c_str();
}
}
namespace GameCore::Definition {
inline void Route::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}
}
namespace GameCore::Definition {
inline float Route::GetMovementCost() const {
    return m_MovementCost;
}
}
namespace GameCore::Definition {
inline void Route::SetMovementCost(float movementCost) {
    m_MovementCost = movementCost;
}
}
namespace GameCore::Definition {
inline const char * Route::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline void Route::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool Route::IsPlacementRequiresOwnedTile() const {
    return m_PlacementRequiresOwnedTile;
}
}
namespace GameCore::Definition {
inline void Route::SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile) {
    m_PlacementRequiresOwnedTile = placementRequiresOwnedTile;
}
}
namespace GameCore::Definition {
inline bool Route::IsPlacementRequiresRoutePresent() const {
    return m_PlacementRequiresRoutePresent;
}
}
namespace GameCore::Definition {
inline void Route::SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent) {
    m_PlacementRequiresRoutePresent = placementRequiresRoutePresent;
}
}
namespace GameCore::Definition {
inline int32 Route::GetPlacementValue() const {
    return m_PlacementValue;
}
}
namespace GameCore::Definition {
inline void Route::SetPlacementValue(int32 placementValue) {
    m_PlacementValue = placementValue;
}
}
namespace GameCore::Definition {
inline uint32 Route::GetRouteTypeHash() const {
    return m_RouteTypeHash;
}
}
namespace GameCore::Definition {
inline void Route::SetRouteType(const char * routeType) {
    if (routeType) {
        m_RouteType = routeType;
        m_RouteTypeHash = GameCore::Utilities::MakeHash(routeType);
    } else {
        m_RouteType.Empty();
        m_RouteTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline bool Route::IsSupportsBridges() const {
    return m_SupportsBridges;
}
}
namespace GameCore::Definition {
inline void Route::SetIsSupportsBridges(bool supportsBridges) {
    m_SupportsBridges = supportsBridges;
}
}
namespace GameCore::Definition {
inline const Era * Route::GetPrereqEraReference() const {
    return m_PrereqEraReference;
}
}
namespace GameCore::Definition {
inline void Route::SetPrereqEraReference(const Era * prereqEraReference) {
    m_PrereqEraReference = prereqEraReference;
}
}
namespace GameCore::Definition {
inline void Route::SetValidBuildUnits(Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    m_ValidBuildUnits = std::move(validBuildUnits);
}
}
