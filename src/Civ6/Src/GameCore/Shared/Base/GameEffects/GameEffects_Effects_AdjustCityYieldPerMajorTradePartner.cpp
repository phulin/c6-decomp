#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Trade.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustCityYieldPerMajorTradePartner.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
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
#include "au/GameEffects/Effects/AdjustCityYieldPerMajorTradePartner.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23496b0
const char * AdjustCityYieldPerMajorTradePartner::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_PER_MAJOR_TRADE_PARTNER"; }

// Linux XP2 RVA 0x23496c0
void AdjustCityYieldPerMajorTradePartner::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23496d0
bool AdjustCityYieldPerMajorTradePartner::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0);
    m_YieldType = static_cast<GameCore::YieldTypes>(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2349790
bool AdjustCityYieldPerMajorTradePartner::Apply(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerMajorTradePartner(m_YieldType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23497e0
bool AdjustCityYieldPerMajorTradePartner::Remove(GameEffects::CityReference object) {
    object->EditTrade().ChangeYieldPerMajorTradePartner(m_YieldType, m_Amount * GameCore::FixedPoint(-1));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCityYieldPerMajorTradePartner>> autoregAdjustCityYieldPerMajorTradePartner;
}
