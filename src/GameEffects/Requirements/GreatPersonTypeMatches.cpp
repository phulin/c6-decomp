#include "GameEffects/Requirements/GreatPersonTypeMatches.hpp"
#include "GameCore/Game/Signals.hpp"
#include "c6elems.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/UnitHasPromotion.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameCore/Player/UnitID.hpp"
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

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/GreatPersonTypeMatches.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::GreatPersonTypeMatches>> autoregGreatPersonTypeMatches;
}
