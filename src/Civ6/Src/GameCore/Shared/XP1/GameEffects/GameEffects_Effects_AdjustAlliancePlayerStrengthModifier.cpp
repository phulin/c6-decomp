#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustAlliancePlayerStrengthModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustUnitStrengthFromCulturalIdentity.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantStrengthPerAdjacentUnitType.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a1a40
const char * AdjustAlliancePlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1a50
void AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a1a60
bool AdjustAlliancePlayerStrengthModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a1b40
bool AdjustAlliancePlayerStrengthModifier::Apply(const GameEffects::ModifierObjectReference & object, int) {
    auto * alliance = m_Owner->QueryInterface<GameEffects::IAllianceInterface>();
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (alliance && proposedCombat) {
        const auto players = alliance->GetAlliance();
        const auto firstPlayer = std::get<0>(players);
        const auto secondPlayer = std::get<1>(players);
        auto * combat = proposedCombat->EditCombat();
        if (combat->HasPlayer(firstPlayer))
            combat->AdjustPlayerStrengthModifier(firstPlayer, m_Amount);
        else
            combat->AdjustPlayerStrengthModifier(secondPlayer, m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x23a1bc0
bool AdjustAlliancePlayerStrengthModifier::Remove(const GameEffects::ModifierObjectReference & object, int) {
    auto * alliance = m_Owner->QueryInterface<GameEffects::IAllianceInterface>();
    auto * proposedCombat = object->QueryInterface<GameEffects::IProposedCombatInterface>();
    if (alliance && proposedCombat) {
        const auto players = alliance->GetAlliance();
        const auto firstPlayer = std::get<0>(players);
        const auto secondPlayer = std::get<1>(players);
        auto * combat = proposedCombat->EditCombat();
        if (combat->HasPlayer(firstPlayer))
            combat->AdjustPlayerStrengthModifier(firstPlayer, 0 - m_Amount);
        else
            combat->AdjustPlayerStrengthModifier(secondPlayer, 0 - m_Amount);
    }
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>> autoregAdjustAlliancePlayerStrengthModifier;
}
