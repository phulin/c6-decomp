#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustTradeRouteCapacityOnMeeting.h"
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
#include "au/GameEffects/Effects/AdjustTradeRouteCapacityOnMeeting.cpp.h"

// Linux XP2 RVA 0x2354990
bool GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23548b0
const char * AdjustTradeRouteCapacityOnMeeting::GetTypeName() { return "EFFECT_ADJUST_PLAYER_TRADE_ROUTE_CAPACITY_ON_MEETING"; }

// Linux XP2 RVA 0x23548c0
void AdjustTradeRouteCapacityOnMeeting::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23548d0
bool AdjustTradeRouteCapacityOnMeeting::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2354950
bool AdjustTradeRouteCapacityOnMeeting::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeTradeRouteCapacityIncreaseOnMeeting(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2354970
bool AdjustTradeRouteCapacityOnMeeting::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeTradeRouteCapacityIncreaseOnMeeting(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustTradeRouteCapacityOnMeeting>> autoregAdjustTradeRouteCapacityOnMeeting;
}
