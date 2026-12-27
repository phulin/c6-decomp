#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyNewWarmonger.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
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
#include "au/GameEffects/Effects/DiplomacyNewWarmonger.cpp.h"

// Linux XP2 RVA 0x23dc2f0
bool GameEffects::Effects::DiplomacyNewWarmonger::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dc260
bool DiplomacyNewWarmonger::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const int grievances = GetOwner()->GetDiplomacy().GetGrievancesFromPlayer(object->GetID());
    int value = 0;
    if (grievances > 0) {
        value = grievances * m_PercentOfGrievances / -100;
        if (value < m_LowerLimit)
            value = m_LowerLimit;
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc2e0
bool DiplomacyNewWarmonger::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dc170
const char * DiplomacyNewWarmonger::GetTypeName() { return "EFFECT_DIPLOMACY_NEW_WARMONGER"; }

// Linux XP2 RVA 0x23dc180
void DiplomacyNewWarmonger::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2438a70
const char * DiplomacyNewWarmonger::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_GRIEVANCES";
}

// Linux XP2 RVA 0x23dc190
bool DiplomacyNewWarmonger::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_LowerLimit = args.GetNumericValue("LowerLimit", -60).AsInt();
    m_PercentOfGrievances = args.GetNumericValue("PercentOfGrievances", 10).AsInt();
    return true;
}


// Linux XP2 RVA 0x23dc300
void DiplomacyNewWarmonger::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyNewWarmonger.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNewWarmonger>> autoregDiplomacyNewWarmonger;
}
