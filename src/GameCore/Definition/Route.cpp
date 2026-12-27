#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include <utility>
#include "GameCore/Definition/Route.inl"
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
#include "au/GameCore/Definition/Route.cpp.h"

namespace GameCore::Definition {





































// Linux XP2 RVA 0x2216880
void Route::SetPrereqEra(const char * prereqEra) {
    if (prereqEra) m_PrereqEra = ::String::Basic(prereqEra);
    else m_PrereqEra.Clear();
}



// Linux XP2 RVA 0x22168e0
void Route::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
    m_RouteTypeHash = routeType ? GameCore::Utilities::MakeHash(routeType) : 0;
}











} // namespace GameCore::Definition
