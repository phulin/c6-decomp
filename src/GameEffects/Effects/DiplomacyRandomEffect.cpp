#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyRandomEffect.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
#include "au/GameEffects/Effects/DiplomacyRandomEffect.cpp.h"

// Linux XP2 RVA 0x23acf40
bool GameEffects::Effects::DiplomacyRandomEffect::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

const int DiplomacyRandomEffect::RELATIONSHIP_SET = GameCore::Utilities::MakeHash("RELATIONSHIP_SET");

// Linux XP2 RVA 0x23ace00
bool DiplomacyRandomEffect::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    const auto otherPlayer = object->GetID();
    auto & applied = GetOwner()->EditDiplomacy().EditBlackboard().Get<bool>(
        modifierId, RELATIONSHIP_SET, static_cast<int>(otherPlayer));
    if (!applied) {
        applied = true;

        const GameCore::FixedPoint firstImpression(
            static_cast<float>(GetOwner()->GetDiplomacy().GetBlackboard().GetFirstImpression(otherPlayer)) * 0.01f);
        int modifierValue = (firstImpression *
            GameCore::FixedPoint(static_cast<int>(m_MaxRandomValue * 2 + 1)) -
            GameCore::FixedPoint(static_cast<int>(m_MaxRandomValue))).AsInt();
        if (object->IsHuman()) {
            modifierValue += m_DifficultyOffset;
        }
        SetModifierValue(modifierValue);
    }

    DiplomacySimpleEffect::Apply(object, modifierId);
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23acd10
const char * DiplomacyRandomEffect::GetTypeName() { return "EFFECT_DIPLOMACY_RANDOM"; }

// Linux XP2 RVA 0x23acd20
void DiplomacyRandomEffect::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2436ba0
const char * DiplomacyRandomEffect::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RANDOM";
}

// Linux XP2 RVA 0x23acf30
bool DiplomacyRandomEffect::Remove(const GameEffects::PlayerReference & object, int modifierId) { return true; }

// Linux XP2 RVA 0x23acd30
bool DiplomacyRandomEffect::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_MaxRandomValue = args.GetNumericValue("RandomRange", 3).AsInt();
    m_DifficultyOffset = args.GetNumericValue("DifficultyOffset", 0).AsInt();
    return true;
}


// Linux XP2 RVA 0x23acf50
void DiplomacyRandomEffect::PushTextArguments(LocalizedString& str, int modifierId, ModifierObjectReference subject) const {
    DiplomacySimpleEffect::PushTextArguments(str, modifierId, subject);
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/DiplomacyRandomEffect.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>> autoregDiplomacyRandomEffect;
}
