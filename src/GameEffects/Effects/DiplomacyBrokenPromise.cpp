#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyBrokenPromise.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/DiplomacyBlackboard.hpp"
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
#include "au/GameEffects/Effects/DiplomacyBrokenPromise.cpp.h"

// Linux XP2 RVA 0x2366980
bool GameEffects::Effects::DiplomacyBrokenPromise::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23668b0
bool DiplomacyBrokenPromise::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    GetOwner()->GetID();
    const GameCore::PlayerTypes other = object->GetID();
    const int count = GetOwner()->GetDiplomacy().GetBlackboard().GetBrokenPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(m_ModifierPerTransgression * count, object->GetID());
        GetOwner()->EditDiplomacy().EditBlackboard().ResetBrokenPromisesOn(other);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacyBrokenPromise::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x2366800
const char * DiplomacyBrokenPromise::GetTypeName() { return "EFFECT_DIPLOMACY_BROKEN_PROMISE"; }

// Linux XP2 RVA 0x2366810
void DiplomacyBrokenPromise::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434090
const char * DiplomacyBrokenPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BROKEN_PROMISE";
}

// Linux XP2 RVA 0x2366970
bool DiplomacyBrokenPromise::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2366820
bool DiplomacyBrokenPromise::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -6).AsInt();
    return true;
}


// Linux XP2 RVA 0x2366990
void DiplomacyBrokenPromise::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyBrokenPromise.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPromise>> autoregDiplomacyBrokenPromise;
}
