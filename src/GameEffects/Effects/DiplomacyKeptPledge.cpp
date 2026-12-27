#include "FixedPointT.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/Effects/DiplomacyKeptPledge.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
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
#include "au/GameEffects/Effects/DiplomacyKeptPledge.cpp.h"

// Linux XP2 RVA 0x23acad0
bool GameEffects::Effects::DiplomacyKeptPledge::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aca00
bool DiplomacyKeptPledge::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const GameCore::PlayerTypes owner = GetOwner()->GetID();
    const GameCore::PlayerTypes other = object->GetID();
    const int count = GameCore::Context::Globals::GetPlayer(owner)
        .GetDiplomacy().GetBlackboard().GetKeptPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(m_ModifierPerKeptPledge * count, other);
        GameCore::Context::Globals::EditPlayer(owner).EditDiplomacy().EditBlackboard()
            .ChangeKeptPledgesOn(other, -count);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacySimpleEffect::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x23ac950
const char * DiplomacyKeptPledge::GetTypeName() { return "EFFECT_DIPLOMACY_KEPT_PLEDGE"; }

// Linux XP2 RVA 0x23ac960
void DiplomacyKeptPledge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436b40
const char * DiplomacyKeptPledge::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PLEDGE";
}

// Linux XP2 RVA 0x23acac0
bool DiplomacyKeptPledge::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x23ac970
bool DiplomacyKeptPledge::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerKeptPledge = args.GetNumericValue("ModifierPerKeptPledge", 4).AsInt();
    return true;
}


// Linux XP2 RVA 0x23acae0
void DiplomacyKeptPledge::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyKeptPledge.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyKeptPledge>> autoregDiplomacyKeptPledge;
}
