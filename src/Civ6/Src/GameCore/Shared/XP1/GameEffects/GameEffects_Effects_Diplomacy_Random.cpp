#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_Diplomacy_Random.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::DiplomacyRandomEffect>> autoregDiplomacyRandomEffect;
}
