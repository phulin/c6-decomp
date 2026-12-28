#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantUnitTypeUnlimitedPromotionChoices.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Objects/Emergency.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantUnitTypeUnlimitedPromotionChoices.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e7b0
const char * GrantUnitTypeUnlimitedPromotionChoices::GetTypeName() { return "EFFECT_GRANT_UNIT_TYPE_UNLIMITED_PROMOTION_CHOICES"; }

// Linux XP2 RVA 0x236e7c0
void GrantUnitTypeUnlimitedPromotionChoices::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("UnitType")
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e800
bool GrantUnitTypeUnlimitedPromotionChoices::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_UnitType = GameCore::UnitTypes(
        args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x236e870
bool GrantUnitTypeUnlimitedPromotionChoices::Apply(GameEffects::PlayerReference object) {
    object->EditUnits().AddUnlimitedPromotionChoiceUnitType(m_UnitType);
    return true;
}

// Linux XP2 RVA 0x236e890
bool GrantUnitTypeUnlimitedPromotionChoices::Remove(GameEffects::PlayerReference object) {
    object->EditUnits().RemoveUnlimitedPromotionChoiceUnitType(m_UnitType);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitTypeUnlimitedPromotionChoices.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitTypeUnlimitedPromotionChoices>> autoregGrantUnitTypeUnlimitedPromotionChoices;
}
