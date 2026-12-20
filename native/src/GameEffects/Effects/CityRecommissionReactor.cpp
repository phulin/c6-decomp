#include "GameEffects/Effects/CityRecommissionReactor.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d98e0
const char * CityRecommissionReactor::GetTypeName() { return "EFFECT_CITY_RECOMMISSION_REACTOR"; }

// Linux XP2 RVA 0x23d98f0
void CityRecommissionReactor::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d9900
bool CityRecommissionReactor::Initialize(const GameEffects::EffectParameters &) {
    return true;
}

// Linux XP2 RVA 0x23d99f0
bool CityRecommissionReactor::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects
