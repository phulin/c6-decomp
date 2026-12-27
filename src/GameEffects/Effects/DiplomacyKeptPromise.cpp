#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyKeptPromise.hpp"
#include "GameCore/Context/Globals.hpp"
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
#include "au/GameEffects/Effects/DiplomacyKeptPromise.cpp.h"

// Linux XP2 RVA 0x23674d0
bool GameEffects::Effects::DiplomacyKeptPromise::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2367400
bool DiplomacyKeptPromise::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto owner = GetOwner()->GetID();
    const auto other = object->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner).GetDiplomacy().GetBlackboard().GetKeptPromisesOn(other);
    if (count > 0) {
        AccumulateExtraValue(m_ModifierPerKeptPromise * count, other);
        GameCore::Context::Globals::EditPlayer(owner).EditDiplomacy().EditBlackboard().ChangeKeptPromisesOn(other, -count);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacySimpleEffect::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x2367350
const char * DiplomacyKeptPromise::GetTypeName() { return "EFFECT_DIPLOMACY_KEPT_PROMISE"; }

// Linux XP2 RVA 0x2367360
void DiplomacyKeptPromise::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2434180
const char * DiplomacyKeptPromise::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PROMISE";
}

// Linux XP2 RVA 0x23674c0
bool DiplomacyKeptPromise::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x2367370
bool DiplomacyKeptPromise::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerKeptPromise = args.GetNumericValue("ModifierPerKeptPromise", 4).AsInt();
    return true;
}


// Linux XP2 RVA 0x23674e0
void DiplomacyKeptPromise::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyKeptPromise.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPromise>> autoregDiplomacyKeptPromise;
}
