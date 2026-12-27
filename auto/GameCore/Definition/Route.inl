#pragma once
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Route.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
namespace GameCore::Definition {
inline void Route::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline Route::~Route() = default;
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
