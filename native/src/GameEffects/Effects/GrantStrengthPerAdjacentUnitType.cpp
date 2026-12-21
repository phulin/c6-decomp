#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"

// Linux XP2 RVA 0x236d3e0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::AttachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236d3f0
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::DetachModifier(int modifierId) {
}

// Linux XP2 RVA 0x236d400
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::BeforeUpdate(int modifierId) {
}

// Linux XP2 RVA 0x236d410
void GameEffects::Effects::GrantStrengthPerAdjacentUnitType::AfterUpdate(int modifierId) {
}

// Linux XP2 RVA 0x24348a0
bool GameEffects::Effects::GrantStrengthPerAdjacentUnitType::SupportsRemove() const {
    return true;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236d290
const char * GrantStrengthPerAdjacentUnitType::GetTypeName() {
    return "EFFECT_GRANT_STRENGTH_PER_ADJACENT_UNIT_TYPE";
}

// Linux XP2 RVA 0x236d2a0
void GrantStrengthPerAdjacentUnitType::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236d6a0
bool GrantStrengthPerAdjacentUnitType::Remove(const GameEffects::ModifierObjectReference &, int) { return true; }

// Linux XP2 RVA 0x236d2b0
bool GrantStrengthPerAdjacentUnitType::Initialize(const GameEffects::EffectParameters & parameters) {
    m_Owner = parameters.Owner;
    GameEffects::ArgumentProcessor args(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_ModifierId = parameters.Definition->GetId();
    m_iAmountPerType = args.GetNumericValue("Amount", 0).AsInt();
    m_eUnitType = GameCore::UnitTypes(args.GetDefinitionIndex(
        "UnitType", GameCore::Definitions::GetUnitDefinitions(), -1));
    return true;
}

// Linux XP2 RVA 0x236d6e0
bool GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const { return false; }

// Linux XP2 RVA 0x236d6f0
bool GrantStrengthPerAdjacentUnitType::GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const { return false; }

} // namespace GameEffects::Effects
