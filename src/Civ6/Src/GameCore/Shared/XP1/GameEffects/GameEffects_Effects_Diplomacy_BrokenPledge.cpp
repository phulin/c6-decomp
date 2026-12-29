#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_Diplomacy_BrokenPledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_Warning.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_ConvertCity.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_DiplomacyCulturalId.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_Diplomacy_Tension.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/DiplomacyBrokenPledge.cpp.h"

// Linux XP2 RVA 0x23ac8f0
bool GameEffects::Effects::DiplomacyBrokenPledge::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ac820
bool DiplomacyBrokenPledge::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    GetOwner()->GetID();
    const GameCore::PlayerTypes other = object->GetID();
    const int count = GetOwner()->GetDiplomacy().GetBlackboard().GetBrokenPledgesOn(other);
    if (count > 0) {
        AccumulateExtraValue(m_ModifierPerTransgression * count, object->GetID());
        GetOwner()->EditDiplomacy().EditBlackboard().ResetBrokenPledgesOn(other);
        DiplomacySimpleEffect::Apply(object, modifierId);
        DiplomacyBrokenPledge::Remove(object, modifierId);
    }
    return true;
}

// Linux XP2 RVA 0x23ac770
const char * DiplomacyBrokenPledge::GetTypeName() { return "EFFECT_DIPLOMACY_BROKEN_PLEDGE"; }

// Linux XP2 RVA 0x23ac780
void DiplomacyBrokenPledge::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436b10
const char * DiplomacyBrokenPledge::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BROKEN_PLEDGE";
}

// Linux XP2 RVA 0x23ac790
bool DiplomacyBrokenPledge::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_ModifierPerTransgression = args.GetNumericValue("ModifierPerTransgression", -6).AsInt();
    return true;
}

// Linux XP2 RVA 0x23ac8e0
bool DiplomacyBrokenPledge::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23ac900
void DiplomacyBrokenPledge::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyBrokenPledge>> autoregDiplomacyBrokenPledge;
}
