#include "GameEffects/Effects/AdjustPreventStructuralDamage.hpp"
#include "GameCore/City/Gold.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "au/GameEffects/Effects/AdjustPreventStructuralDamage.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d61d0
const char * AdjustPreventStructuralDamage::GetTypeName() { return "EFFECT_ADJUST_PREVENT_STRUCTURAL_DAMAGE"; }

// Linux XP2 RVA 0x23d61e0
void AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d61f0
bool AdjustPreventStructuralDamage::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bPreventStructuralDamage = args.GetBooleanValue("Prevent", false);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPreventStructuralDamage.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPreventStructuralDamage>> autoregAdjustPreventStructuralDamage;
}
