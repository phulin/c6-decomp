#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyTension>> autoregDiplomacyTension;
}
