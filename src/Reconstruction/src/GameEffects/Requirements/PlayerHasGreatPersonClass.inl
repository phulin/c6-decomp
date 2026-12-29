#include "Reconstruction/inc/GameEffects/Requirements/PlayerHasGreatPersonClass.hpp"

namespace GameEffects::Requirements {

void PlayerHasGreatPersonClass::GetTypeInfo(GameEffects::TypeInfo &) {}

// Windows XP2 RVA 0x931c80
PlayerHasGreatPersonClass::~PlayerHasGreatPersonClass() {
    m_OnGreatPersonCreated.Unsubscribe();
    m_OnGreatPersonActivated.Unsubscribe();
    m_OnUnitRetreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
}

// Windows XP2 RVA 0x7fde90
const char* PlayerHasGreatPersonClass::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON_CLASS";
}

// Windows XP2 RVA 0x7efbe0
bool PlayerHasGreatPersonClass::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eGreatPersonClass = GameCore::GreatPersonClassTypes(arguments.GetDefinitionIndex(
        "GreatPersonClass", GameCore::Definitions::GetGreatPersonClassDefinitions(), UINT32_MAX));

    m_OnGreatPersonCreated = parameters.GameEffects.GetSignals().OnGreatPersonCreated.Subscribe(
        [this](GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes,
               GameCore::YieldTypes, int) {
            OnUnitChanged(unit);
        });
    m_OnGreatPersonActivated = parameters.GameEffects.GetSignals().OnGreatPersonActivated.Subscribe(
        [this](GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes) {
            OnUnitChanged(unit);
        });
    m_OnUnitRetreated = parameters.GameEffects.GetSignals().OnUnitRetreated.Subscribe(
        [this](GameCore::Unit::Instance * unit) {
            OnUnitChanged(unit);
        });
    m_OnUnitDestroyed = parameters.GameEffects.GetSignals().OnUnitDestroyed.Subscribe(
        [this](GameCore::Unit::Instance * unit) {
            OnUnitChanged(unit);
        });
    return true;
}

// Windows XP2 RVA 0x96d4f0
void PlayerHasGreatPersonClass::OnUnitChanged(GameCore::Unit::Instance * unit) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (!context) return;
    const auto* player = context->GetPlayer();
    if (!player) return;
    if (unit->GetOwner() == player->GetID()) Invalidate();
}

// Windows XP2 RVA 0x7f01b0
RequirementState PlayerHasGreatPersonClass::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (!context) return RequirementState::NotMet;
    const auto* player = context->GetPlayer();
    if (!player) return RequirementState::NotMet;
    for (auto unit = player->GetUnits().Begin(); unit != player->GetUnits().End(); ++unit) {
        if (!unit->IsGreatPerson() || unit->IsDelayedDeath()) continue;
        const auto person = unit->GetGreatPerson();
        if (person.GetClass() == m_eGreatPersonClass) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPersonClass>> autoregPlayerHasGreatPersonClass;
}
