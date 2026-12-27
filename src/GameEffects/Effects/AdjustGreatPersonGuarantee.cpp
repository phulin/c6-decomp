#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/AdjustGreatPersonGuarantee.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustGreatPersonGuarantee.cpp.h"

// Linux XP2 RVA 0x234d090
bool GameEffects::Effects::AdjustGreatPersonGuarantee::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cf70
const char * AdjustGreatPersonGuarantee::GetTypeName() { return "EFFECT_ADJUST_GREAT_PERSON_GUARANTEE"; }

// Linux XP2 RVA 0x234cf80
void AdjustGreatPersonGuarantee::GetTypeInfo(GameEffects::TypeInfo &) {}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234cf90
bool AdjustGreatPersonGuarantee::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_GreatPersonClass = GameCore::GreatPersonClassTypes(
        args.GetDefinitionIndex("GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), -1));
    m_Era = GameCore::EraTypes(args.GetDefinitionIndex("EraType", GameCore::Definitions::GetEraDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x234d080
bool AdjustGreatPersonGuarantee::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustGreatPersonGuarantee.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustGreatPersonGuarantee>> autoregAdjustGreatPersonGuarantee;
}
