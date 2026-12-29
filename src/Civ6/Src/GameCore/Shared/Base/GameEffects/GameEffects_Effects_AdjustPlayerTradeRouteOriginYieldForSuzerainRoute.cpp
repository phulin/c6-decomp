#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerTradeRouteOriginYieldForSuzerainRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerTradeRouteOriginYieldForSuzerainRoute.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2351270
const char * AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_ORIGIN_YIELD_FOR_SUZERAIN_ROUTE"; }

// Linux XP2 RVA 0x2351280
void AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2351290
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = GameCore::YieldTypes(args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x2351350
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeOriginYieldForSuzerainRoute(m_YieldType, m_Amount);
    return false;
}

// Linux XP2 RVA 0x23513a0
bool AdjustPlayerTradeRouteOriginYieldForSuzerainRoute::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeOriginYieldForSuzerainRoute(m_YieldType, -m_Amount);
    return false;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerTradeRouteOriginYieldForSuzerainRoute>> autoregAdjustPlayerTradeRouteOriginYieldForSuzerainRoute;
}
