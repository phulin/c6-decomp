#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyNoPledge.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Context/Globals.hpp"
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
#include "au/GameEffects/Effects/DiplomacyNoPledge.cpp.h"

// Linux XP2 RVA 0x23accb0
bool GameEffects::Effects::DiplomacyNoPledge::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23acbe0
bool DiplomacyNoPledge::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto owner = GetOwner();
    const auto ownerId = owner->GetID();
    const auto otherPlayer = object->GetID();
    const int noPledges = GameCore::Context::Globals::GetPlayer(ownerId)
                              .GetDiplomacy().GetBlackboard().GetNoPledgesOn(otherPlayer);
    if (noPledges > 0) {
        AccumulateExtraValue(m_ModifierPerTransgression * noPledges, otherPlayer);
        GameCore::Context::Globals::EditPlayer(ownerId).EditDiplomacy().EditBlackboard()
            .ChangeNoPledgesOn(otherPlayer, -noPledges);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacySimpleEffect::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x23acb30
const char * DiplomacyNoPledge::GetTypeName() { return "EFFECT_DIPLOMACY_NO_PLEDGE"; }

// Linux XP2 RVA 0x23acb40
void DiplomacyNoPledge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436b70
const char * DiplomacyNoPledge::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_NO_PLEDGE";
}

// Linux XP2 RVA 0x23acca0
bool DiplomacyNoPledge::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x23acb50
bool DiplomacyNoPledge::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -3).AsInt();
    return true;
}


// Linux XP2 RVA 0x23accc0
void DiplomacyNoPledge::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyNoPledge.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyNoPledge>> autoregDiplomacyNoPledge;
}
