#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustForbidLandRoute.h"
#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.parts/HeroesManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.parts/Instance.auto.inl"
#endif
#include "au/GameEffects/Effects/PlayerModifiers.cpp.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustForbidLandRoute.cpp.h"

// Linux XP2 RVA 0x234c5e0
bool GameEffects::Effects::AdjustForbidLandRoute::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c500
const char * AdjustForbidLandRoute::GetTypeName() { return "EFFECT_ADJUST_FORBID_LAND_ROUTE"; }

// Linux XP2 RVA 0x234c510
void AdjustForbidLandRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c520
bool AdjustForbidLandRoute::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Domestic = args.GetBooleanValue("Domestic", false);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustForbidLandRoute>> autoregAdjustForbidLandRoute;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c580
bool AdjustForbidLandRoute::Apply(GameEffects::PlayerReference object) {
    if (m_Domestic) object->EditTrade().AddForbidLandRouteDomestic();
    else object->EditTrade().AddForbidLandRouteInternational();
    return true;
}

// Linux XP2 RVA 0x234c5b0
bool AdjustForbidLandRoute::Remove(GameEffects::PlayerReference object) {
    if (m_Domestic) object->EditTrade().RemoveForbidLandRouteDomestic();
    else object->EditTrade().RemoveForbidLandRouteInternational();
    return true;
}

} // namespace GameEffects::Effects
