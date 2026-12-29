#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustFreeTechBoostFirstTradingPostEachCiv.h"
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
#include "au/GameEffects/Effects/AdjustFreeTechBoostFirstTradingPostEachCiv.cpp.h"

// Linux XP2 RVA 0x234c8b0
bool GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c7d0
const char * AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeName() { return "EFFECT_ADJUST_FREE_TECH_BOOST_FIRST_TRADING_POST_EACH_CIV"; }

// Linux XP2 RVA 0x234c7e0
void AdjustFreeTechBoostFirstTradingPostEachCiv::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234c7f0
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234c870
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFreeTechBoostFirstTradingPostEachCiv(m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c890
bool AdjustFreeTechBoostFirstTradingPostEachCiv::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeFreeTechBoostFirstTradingPostEachCiv(static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustFreeTechBoostFirstTradingPostEachCiv>> autoregAdjustFreeTechBoostFirstTradingPostEachCiv;
}
