#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerWarmongerMultiplier.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerWarmongerMultiplier.cpp.h"

// Linux XP2 RVA 0x23a84c0
bool GameEffects::Effects::AdjustPlayerWarmongerMultiplier::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a83c0
const char * AdjustPlayerWarmongerMultiplier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_WARMONGER_MULTIPLIER"; }

// Linux XP2 RVA 0x23a83d0
void AdjustPlayerWarmongerMultiplier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a83e0
bool AdjustPlayerWarmongerMultiplier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_amount = args.GetNumericValue("Amount", 1).AsFloat();
    return true;
}

// Linux XP2 RVA 0x23a84b0
bool AdjustPlayerWarmongerMultiplier::Remove(GameEffects::PlayerReference object) { return false; }

// Linux XP2 RVA 0x23a8470
bool AdjustPlayerWarmongerMultiplier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().SetWarmongerScalingMultiplier(m_amount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerWarmongerMultiplier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerWarmongerMultiplier>> autoregAdjustPlayerWarmongerMultiplier;
}
