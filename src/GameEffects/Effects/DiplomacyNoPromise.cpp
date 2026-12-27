#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyNoPromise.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/DiplomacyNoPromise.cpp.h"

// Linux XP2 RVA 0x23676b0
bool GameEffects::Effects::DiplomacyNoPromise::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23675e0
bool DiplomacyNoPromise::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const GameCore::PlayerTypes other = object->GetID();
    const int noPromises = GameCore::Context::Globals::GetPlayer(owner)
                               .GetDiplomacy()
                               .GetBlackboard()
                               .GetNoPromisesOn(other);
    if (noPromises > 0) {
        AccumulateExtraValue(m_ModifierPerTransgression * noPromises, other);
        GameCore::Context::Globals::EditPlayer(owner)
            .EditDiplomacy()
            .EditBlackboard()
            .ChangeNoPromisesOn(other, -noPromises);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacySimpleEffect::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x2367530
const char * DiplomacyNoPromise::GetTypeName() { return "EFFECT_DIPLOMACY_NO_PROMISE"; }

// Linux XP2 RVA 0x2367540
void DiplomacyNoPromise::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x24341b0
const char * DiplomacyNoPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_NO_PROMISE";
}

// Linux XP2 RVA 0x23676a0
bool DiplomacyNoPromise::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2367550
bool DiplomacyNoPromise::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -3).AsInt();
    return true;
}


// Linux XP2 RVA 0x23676c0
void DiplomacyNoPromise::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyNoPromise.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPromise>> autoregDiplomacyNoPromise;
}
