#include "GameEffects/Effects/AdjustUnitPromoteNoFinishMoves.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustUnitPromoteNoFinishMoves.cpp.h"

// Linux XP2 RVA 0x235a920
bool GameEffects::Effects::AdjustUnitPromoteNoFinishMoves::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a840
const char * AdjustUnitPromoteNoFinishMoves::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROMOTE_NO_FINISH_MOVES"; }

// Linux XP2 RVA 0x235a850
void AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235a860
bool AdjustUnitPromoteNoFinishMoves::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_NoFinishMoves = args.GetBooleanValue("NoFinishMoves", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustUnitPromoteNoFinishMoves.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustUnitPromoteNoFinishMoves>> autoregAdjustUnitPromoteNoFinishMoves;
}
