#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustPlayerGreatPersonFavorModifier.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustPlayerGreatPersonFavorModifier.cpp.h"

// Linux XP2 RVA 0x23d3c50
bool GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d3b50
const char * AdjustPlayerGreatPersonFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GREATPERSON_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3b60
void AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d3b70
bool AdjustPlayerGreatPersonFavorModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerGreatPersonFavorModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier>> autoregAdjustPlayerGreatPersonFavorModifier;
}
