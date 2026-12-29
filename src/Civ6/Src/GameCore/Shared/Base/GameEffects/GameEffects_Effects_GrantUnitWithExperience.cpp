#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantUnitWithExperience.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantUnitWithExperience>> autoregGrantUnitWithExperience;
}
