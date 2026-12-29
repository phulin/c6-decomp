#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustPlayerProgressDiffTradeBonus.h"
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
#include "au/GameEffects/Effects/AdjustPlayerProgressDiffTradeBonus.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f9a0
const char * AdjustPlayerProgressDiffTradeBonus::GetTypeName() { return "EFFECT_ADJUST_PLAYER_PROGRESS_DIFF_TRADE_BONUS"; }

// Linux XP2 RVA 0x234f9b0
void AdjustPlayerProgressDiffTradeBonus::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f9c0
bool AdjustPlayerProgressDiffTradeBonus::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iTechCivicsPerYield = args.GetNumericValue("TechCivicsPerYield", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x234fa40
bool AdjustPlayerProgressDiffTradeBonus::Apply(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeYieldBonusForProgressDifference(m_iTechCivicsPerYield);
    return true;
}

// Linux XP2 RVA 0x234fa60
bool AdjustPlayerProgressDiffTradeBonus::Remove(GameEffects::PlayerReference object) {
    object->EditTrade().ChangeYieldBonusForProgressDifference(static_cast<int>(0u - m_iTechCivicsPerYield));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>> autoregAdjustPlayerProgressDiffTradeBonus;
}
