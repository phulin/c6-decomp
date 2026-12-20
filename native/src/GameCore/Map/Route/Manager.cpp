#include "GameCore/Map/Route/Manager.hpp"
#include "Data/TypedVariantManager.hpp"
#include "GameCore/Map/Area/Instance.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Portal/AreaInstance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd00d0
void GameCore::Map::Route::Manager::Uninitialize() {
}

// Linux XP2 RVA 0x2bd00e0
void GameCore::Map::Route::Manager::Reset() {
}

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2bd0070
Data::TypedVariantManager * Route::Manager::GetPropertyValueManager() {
    return Map::GetInstance().GetPropertyValueManager();
}

} // namespace GameCore::Map

namespace GameCore::Map {

// Linux XP2 RVA 0x2bcfde0
const GameCore::Map::Route::Manager & Route::Manager::Get() {
    return *static_cast<const Route::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe00
const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Route::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe20
const GameCore::Map::Route::Manager & Route::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Route::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe40
GameCore::Map::Route::Manager & Route::Manager::Edit() {
    return *static_cast<Route::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe60
GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Route::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2bcfe80
GameCore::Map::Route::Manager & Route::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Route::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Map
