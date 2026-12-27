#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyTension.cpp.h"

// Linux XP2 RVA 0x23dc400
bool GameEffects::Effects::DiplomacyTension::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc370
bool DiplomacyTension::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto & relations = GameCore::Game::DiplomaticRelations::Get();
    SetModifierValue(relations.GetTensionScore(GetOwner()->GetID(), object->GetID()));
    DiplomacySimpleEffect::Apply(object, modifierId);
    DiplomacyTension::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc3f0
bool DiplomacyTension::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc350
const char * DiplomacyTension::GetTypeName() { return "EFFECT_DIPLOMACY_TENSION"; }

// Linux XP2 RVA 0x23dc360
void DiplomacyTension::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2438aa0
const char * DiplomacyTension::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TENSION";
}


// Linux XP2 RVA 0x23dc410
void DiplomacyTension::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyTension.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>> autoregDiplomacyTension;
}
