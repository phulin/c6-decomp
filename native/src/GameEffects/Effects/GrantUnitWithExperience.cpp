#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantUnitWithExperience.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x236ebc0
bool GameEffects::Effects::GrantUnitWithExperience::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236e8b0
const char * GrantUnitWithExperience::GetTypeName() { return "EFFECT_GRANT_UNIT_WITH_EXPERIENCE"; }

// Linux XP2 RVA 0x236e8c0
void GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("Experience")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("UniqueOverride")
        .Description("Whether or not to override with unique units")
        .ArgumentType("bool")
        .DefaultValue("False");
}

// Linux XP2 RVA 0x236e960
bool GrantUnitWithExperience::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Experience = args.GetNumericValue("Experience", 0).AsInt();
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    m_UniqueOverride = args.GetBooleanValue("UniqueOverride", false);
    return true;
}

// Linux XP2 RVA 0x236ebb0
bool GrantUnitWithExperience::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects
