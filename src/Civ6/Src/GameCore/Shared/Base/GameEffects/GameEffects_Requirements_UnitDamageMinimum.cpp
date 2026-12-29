#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitDamageMinimum.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "au/GameEffects/Requirements/UnitDamageMinimum.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23961b0
const char * UnitDamageMinimum::GetTypeName() { return "REQUIREMENT_UNIT_DAMAGE_MINIMUM"; }

// Linux XP2 RVA 0x23961c0
void UnitDamageMinimum::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23961d0
bool UnitDamageMinimum::OnInitialize(const RequirementParameters& parameters) {
    const ArgumentProcessor args(parameters);
    const auto minimumAmount = args.GetNumericValue("MinimumAmount", ArgumentNumeric(0)).AsInt();
    auto state = RequirementState::NeverMet;
    auto* combatInterface = GetSubject()->QueryInterface<IProposedCombatInterface>();
    if (combatInterface) {
        const auto* unit = combatInterface->GetCombat()->DefendingUnit;
        if (unit) {
            const int damage = unit->GetDamage();
            if (minimumAmount <= damage) {
                state = RequirementState::AlwaysMet;
            }
            SetState(state);
            return true;
        } else {
            SetState(state);
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::UnitDamageMinimum>> autoregUnitDamageMinimum;
}
