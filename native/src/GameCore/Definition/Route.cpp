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

} // namespace GameCore::Definition
