#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_GreatPersonTypeMatches.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_UnitHasPromotion.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "au/GameEffects/Requirements/GreatPersonTypeMatches.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b57a0
void GreatPersonTypeMatches::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b58e0
// Linux XP2 RVA 0x23b5940
GreatPersonTypeMatches::~GreatPersonTypeMatches() {
    m_OnGreatPersonCreatedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b5790
const char* GreatPersonTypeMatches::GetTypeName() {
    return "REQUIREMENT_GREAT_PERSON_TYPE_MATCHES";
}

// Linux XP2 RVA 0x23b57b0
bool GreatPersonTypeMatches::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eGreatPersonType = GameCore::GreatPersonClassTypes(arguments.GetDefinitionIndex(
        "GreatPersonClassType", GameCore::Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX));

    const auto& subject = GetSubject();
    if (subject->TryQueryInterface<IUnitInterface>()) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnGreatPersonCreatedEventHandle = signals.OnGreatPersonCreated.Subscribe(
            [this](GameCore::Unit::Instance* unit, GameCore::GreatPersonIndividualTypes individual,
                   GameCore::YieldTypes, int) {
                OnGreatPersonCreated(unit, individual);
            });
    }
    return m_eGreatPersonType != GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
}

// Linux XP2 RVA 0x23b5960
GameEffects::RequirementState GreatPersonTypeMatches::Test() {
    auto* unitInterface = GetSubject()->QueryInterface<IUnitInterface>();
    if (unitInterface) {
        const auto* unit = unitInterface->GetUnit();
        if (unit) {
            if (unit->IsGreatPerson()) {
                const auto& kGreatPerson = unit->GetGreatPerson();
                if (m_eGreatPersonType == kGreatPerson.GetClass())
                    return RequirementState::AlwaysMet;
            } else {
                const auto& definitions = GameCore::Definitions::GetGreatPersonClassDefinitions();
                const auto& def = definitions.At(static_cast<unsigned int>(m_eGreatPersonType));
                if (def) {
                    const auto& unitDefinitions = GameCore::Definitions::GetUnitDefinitions();
                    const auto& unitDef = unitDefinitions.Find(def->GetUnitTypeHash());
                    if (unitDef && unit->GetType() == static_cast<GameCore::UnitTypes>(unitDef->GetCollectionIndex()))
                        return RequirementState::NotMet;
                }
            }
        }
    }
    return RequirementState::NeverMet;
}

// Linux XP2 RVA 0x23b5a40
void GreatPersonTypeMatches::OnGreatPersonCreated(
    GameCore::Unit::Instance * pUnit,
    GameCore::GreatPersonIndividualTypes) {
    const auto* subject = GetSubject()->TryQueryInterface<IUnitInterface>();
    if (subject && subject->GetUnitComponentId() == pUnit->GetComponentID()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GreatPersonTypeMatches>> autoregGreatPersonTypeMatches;
}
