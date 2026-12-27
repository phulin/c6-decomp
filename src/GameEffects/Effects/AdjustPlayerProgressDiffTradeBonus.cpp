#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerProgressDiffTradeBonus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerProgressDiffTradeBonus.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerProgressDiffTradeBonus>> autoregAdjustPlayerProgressDiffTradeBonus;
}
