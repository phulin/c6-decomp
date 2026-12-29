#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/CollectionParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IBeliefInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/ICityInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/ICombatResultsInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IGameInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IGovernorInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IPlotInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IPlotYieldsInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IProposedCombatInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/ITeamInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IUnitInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IAllianceInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IDistrictInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IEmergencyInterface.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IRandomInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IReligionInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/ITradeRouteInterface.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.parts/IUnitDeathInterface.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Alliance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_ArtifactExtraction.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_City.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_CombatResults.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_District.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Emergency.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Improvement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Objects_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_PotentialTradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Team.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_TradeRoute.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_UnitDeath.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/ImprovementReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Objects_Governor.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"

namespace GameEffects {

// Linux XP2 RVA 0x241b760
EffectParameters::EffectParameters(GameEffects::Instance & gameEffects, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReference owner)
    : GameEffects(gameEffects), Definition(std::move(definition)), Owner(std::move(owner)) {}

// Linux XP2 RVA 0x243e130 (implicit default constructor)

// Linux XP2 RVA 0x241ea00 (implicit default constructor)

// Linux XP2 RVA 0x243fa80 (implicit default constructor)

// Linux XP2 RVA 0x241f180
template ICityInterface* IModifierObject::QueryInterface<ICityInterface>();

// Linux XP2 RVA 0x241f270
template ITeamInterface* IModifierObject::QueryInterface<ITeamInterface>();

// Linux XP2 RVA 0x241f3a0
template IPlayerInterface* IModifierObject::QueryInterface<IPlayerInterface>();

// Linux XP2 RVA 0x241f420
template IUnitInterface* IModifierObject::QueryInterface<IUnitInterface>();

// Linux XP2 RVA 0x241f4a0
template IProposedCombatInterface* IModifierObject::QueryInterface<IProposedCombatInterface>();

// Linux XP2 RVA 0x241f640
template IPlotInterface* IModifierObject::QueryInterface<IPlotInterface>();

// Linux XP2 RVA 0x241f680
template IPlotYieldsInterface* IModifierObject::QueryInterface<IPlotYieldsInterface>();

// Linux XP2 RVA 0x2421a20
template IGameInterface* IModifierObject::QueryInterface<IGameInterface>();

// Linux XP2 RVA 0x2423440
template IBeliefInterface* IModifierObject::QueryInterface<IBeliefInterface>();

// Linux XP2 RVA 0x2423a20
template IDistrictInterface* IModifierObject::QueryInterface<IDistrictInterface>();

// Linux XP2 RVA 0x2424fb0
template ICombatResultsInterface* IModifierObject::QueryInterface<ICombatResultsInterface>();

// Linux XP2 RVA 0x2426330
template IReligionInterface* IModifierObject::QueryInterface<IReligionInterface>();

// Linux XP2 RVA 0x2427380
template IRandomInterface* IModifierObject::QueryInterface<IRandomInterface>();

// Linux XP2 RVA 0x2427880
template IUnitDeathInterface* IModifierObject::QueryInterface<IUnitDeathInterface>();

// Linux XP2 RVA 0x2427cf0
template IAllianceInterface* IModifierObject::QueryInterface<IAllianceInterface>();

// Linux XP2 RVA 0x2427ef0
template IEmergencyInterface* IModifierObject::QueryInterface<IEmergencyInterface>();

// Linux XP2 RVA 0x2429510
template IGovernorInterface* IModifierObject::QueryInterface<IGovernorInterface>();

// Linux XP2 RVA 0x24296b0
template ITradeRouteInterface* IModifierObject::QueryInterface<ITradeRouteInterface>();

// Linux XP2 RVA 0x241ee30
template ICityInterface* IModifierObject::TryQueryInterface<ICityInterface>();

// Linux XP2 RVA 0x241ee70
template IDistrictInterface* IModifierObject::TryQueryInterface<IDistrictInterface>();

// Linux XP2 RVA 0x241eeb0
template IPlayerInterface* IModifierObject::TryQueryInterface<IPlayerInterface>();

// Linux XP2 RVA 0x241eef0
template IUnitInterface* IModifierObject::TryQueryInterface<IUnitInterface>();

// Linux XP2 RVA 0x2424af0
template IProposedCombatInterface* IModifierObject::TryQueryInterface<IProposedCombatInterface>();

// Linux XP2 RVA 0x2424c50
template IReligionInterface* IModifierObject::TryQueryInterface<IReligionInterface>();

// Linux XP2 RVA 0x2426cc0
template IPlotInterface* IModifierObject::TryQueryInterface<IPlotInterface>();

// Linux XP2 RVA 0x2426d20
template IPlotYieldsInterface* IModifierObject::TryQueryInterface<IPlotYieldsInterface>();

// Linux XP2 RVA 0x2427810
template IUnitDeathInterface* IModifierObject::TryQueryInterface<IUnitDeathInterface>();

// Linux XP2 RVA 0x2429290
template ICombatResultsInterface* IModifierObject::TryQueryInterface<ICombatResultsInterface>();

// Linux XP2 RVA 0x242acf0
template IEmergencyInterface* IModifierObject::TryQueryInterface<IEmergencyInterface>();

// Linux XP2 RVA 0x2be2280
template IAllianceInterface* IModifierObject::TryQueryInterface<IAllianceInterface>();

// Linux XP2 RVA 0x241e7a0 (implicit default constructor)

// Linux XP2 RVA 0x241ecd0 (implicit default constructor)

// Linux XP2 RVA 0x2450240 (implicit default constructor)

// Linux XP2 RVA 0x241d7d0 (implicit default constructor)

// Linux XP2 RVA 0x241ece0 (implicit default constructor)

// Linux XP2 RVA 0x244d010 (implicit default constructor)

// Linux XP2 RVA 0x241e040
RequirementParameters::RequirementParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject)
    : GameEffects(gameEffects), Definition(std::move(definition)),
      Context(std::move(context)), Subject(std::move(subject)) {}

// Linux XP2 RVA 0x241e130
RequirementSetParameters::RequirementSetParameters(GameEffects::Instance & gameEffects, GameEffects::RequirementSetDefinitionReference definition, GameEffects::ModifierObjectReference context, GameEffects::ModifierObjectReference subject)
    : GameEffects(gameEffects), Definition(std::move(definition)),
      Context(std::move(context)), Subject(std::move(subject)) {}

} // namespace GameEffects

namespace GameEffects::Objects {

// In XP2 these destructors share the ModifierObject body at 0x23358c0.
// Keep their definitions together so Clang can emit the same aliases.

} // namespace GameEffects::Objects

namespace GameEffects {

// Linux XP2 RVA 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) noexcept {
    switch (static_cast<unsigned>(curState)) {
        case 0: return "[ICON_Bolt]";
        case 1: return "[ICON_Checkmark]";
        case 2: return "[ICON_CheckSuccess]";
        case 3: return "[ICON_CheckFail]";
        default: return nullptr;
    }
}

} // namespace GameEffects
