#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Route.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e0a0
void Route::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x226d110
Route::Route() = default;

// Linux XP2 RVA 0x227ffe0
// Linux XP2 RVA 0x2280030
Route::~Route() = default;

// Linux XP2 RVA 0x23205f0
int32 Route::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226d1b0
void Route::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x261fb00
uint32 Route::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2300a70
void Route::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2300fa0
uint32 Route::GetTypeHash() const {
    return m_RouteTypeHash;
}

// Linux XP2 RVA 0x231e0d0
const char * Route::GetTypeName() const {
    return m_RouteType.c_str();
}

// Linux XP2 RVA 0x2216840
void Route::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Empty();
}

// Linux XP2 RVA 0x2b98630
float Route::GetMovementCost() const {
    return m_MovementCost;
}

// Linux XP2 RVA 0x226d1c0
void Route::SetMovementCost(float movementCost) {
    m_MovementCost = movementCost;
}

// Linux XP2 RVA 0x295bdd0
const char * Route::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x2216860
void Route::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2bcea50
bool Route::IsPlacementRequiresOwnedTile() const {
    return m_PlacementRequiresOwnedTile;
}

// Linux XP2 RVA 0x226d1d0
void Route::SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile) {
    m_PlacementRequiresOwnedTile = placementRequiresOwnedTile;
}

// Linux XP2 RVA 0x2bcea40
bool Route::IsPlacementRequiresRoutePresent() const {
    return m_PlacementRequiresRoutePresent;
}

// Linux XP2 RVA 0x226d1e0
void Route::SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent) {
    m_PlacementRequiresRoutePresent = placementRequiresRoutePresent;
}

// Linux XP2 RVA 0x242d630
int32 Route::GetPlacementValue() const {
    return m_PlacementValue;
}

// Linux XP2 RVA 0x226d1f0
void Route::SetPlacementValue(int32 placementValue) {
    m_PlacementValue = placementValue;
}

// Linux XP2 RVA 0x2216880
void Route::SetPrereqEra(const char * prereqEra) {
    if (prereqEra) m_PrereqEra = ::String::Basic(prereqEra);
    else m_PrereqEra.Clear();
}

// Linux XP2 RVA 0x2bcead0
uint32 Route::GetRouteTypeHash() const {
    return m_RouteTypeHash;
}

// Linux XP2 RVA 0x22168e0
void Route::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
    m_RouteTypeHash = routeType ? GameCore::Utilities::MakeHash(routeType) : 0;
}

// Linux XP2 RVA 0x2bce960
bool Route::IsSupportsBridges() const {
    return m_SupportsBridges;
}

// Linux XP2 RVA 0x226d200
void Route::SetIsSupportsBridges(bool supportsBridges) {
    m_SupportsBridges = supportsBridges;
}

// Linux XP2 RVA 0x2b98620
const Era * Route::GetPrereqEraReference() const {
    return m_PrereqEraReference;
}

// Linux XP2 RVA 0x2320610
void Route::SetPrereqEraReference(const Era * prereqEraReference) {
    m_PrereqEraReference = prereqEraReference;
}

// Linux XP2 RVA 0x2320900
void Route::SetValidBuildUnits(Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    m_ValidBuildUnits = std::move(validBuildUnits);
}

} // namespace GameCore::Definition
