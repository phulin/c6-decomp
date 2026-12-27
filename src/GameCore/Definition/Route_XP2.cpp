#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/Route_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Route.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "au/GameCore/Definition/Route_XP2.cpp.h"

namespace GameCore::Definition {



// Linux XP2 RVA 0x231e190
const char * Route_XP2::GetTypeName() const {
    return m_RouteType.c_str();
}





















// Linux XP2 RVA 0x2216d00
void Route_XP2::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x2216d60
void Route_XP2::SetRouteType(const char * routeType) {
    if (routeType) m_RouteType = routeType;
    else m_RouteType.Empty();
    m_RouteTypeHash = routeType ? GameCore::Utilities::MakeHash(routeType) : 0;
}







} // namespace GameCore::Definition
