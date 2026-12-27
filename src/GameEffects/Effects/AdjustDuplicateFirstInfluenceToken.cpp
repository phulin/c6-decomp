#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustDuplicateFirstInfluenceToken.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/AllianceEffect.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustDuplicateFirstInfluenceToken.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234b200
const char * AdjustDuplicateFirstInfluenceToken::GetTypeName() { return "EFFECT_ADJUST_DUPLICATE_FIRST_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x234b210
void AdjustDuplicateFirstInfluenceToken::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234b220
bool AdjustDuplicateFirstInfluenceToken::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustDuplicateFirstInfluenceToken.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustDuplicateFirstInfluenceToken>> autoregAdjustDuplicateFirstInfluenceToken;
}
