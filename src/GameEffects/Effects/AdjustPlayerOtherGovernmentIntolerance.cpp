#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerOtherGovernmentIntolerance.hpp"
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
#include "au/GameEffects/Effects/AdjustPlayerOtherGovernmentIntolerance.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234f670
const char * AdjustPlayerOtherGovernmentIntolerance::GetTypeName() { return "EFFECT_ADJUST_PLAYER_OTHER_GOVERNMENT_INTOLERANCE"; }

// Linux XP2 RVA 0x234f680
void AdjustPlayerOtherGovernmentIntolerance::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x234f690
bool AdjustPlayerOtherGovernmentIntolerance::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iOtherGovernmentIntoleranceMod1 = args.GetNumericValue("IntoleranceMultiplier", 1).AsInt();
    m_iOtherGovernmentIntoleranceMod2 = args.GetNumericValue("SameEraIntoleranceFlatBonus", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerOtherGovernmentIntolerance.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerOtherGovernmentIntolerance>> autoregAdjustPlayerOtherGovernmentIntolerance;
}
