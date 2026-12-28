#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameEffects/Effects/GrantUnitWithExperience.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/GrantUnitWithExperience.cpp.h"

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
        .ArgumentType(::GameEffects::ArgumentTypes::DATABASE)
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

// Linux XP2 RVA 0x236ea50
bool GrantUnitWithExperience::Apply(GameEffects::UnitReference object) {
    GameCore::UnitTypes unitType = m_UnitType;
    GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(object->GetOwner());
    if (object->GetOwner() != GameCore::PlayerTypes::NO_PLAYER && m_UniqueOverride) {
        unitType = player.GetUnits().GetBuildUnit(m_UnitType);
    }

    GameCore::Definitions::GetUnitDefinitions().Find(static_cast<uint32_t>(m_UnitType));
    const GameCore::PlotCoord location = object->GetPlot()->GetLocation();
    if (location.IsValid()) {
        GameCore::Unit::Instance * unit = GameCore::Unit::Manager::Edit().InitUnit(&player, unitType, location);
        if (unit != nullptr) {
            if (m_Experience >= 0) {
                unit->EditExperience().ChangeExperience(m_Experience);
            } else {
                const int experienceNeeded = unit->GetExperience().GetExperienceForNextLevel()
                    - unit->GetExperience().GetExperiencePoints();
                unit->EditExperience().ChangeExperience(experienceNeeded);
            }
            GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(unit, nullptr);
            player.EditStats().UnitConstructed(unit);
        }
    }
    return true;
}

// Linux XP2 RVA 0x236ebb0
bool GrantUnitWithExperience::Remove(GameEffects::UnitReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/GrantUnitWithExperience.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>> autoregGrantUnitWithExperience;
}
