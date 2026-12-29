#include "GameCore/ParentPtr.inl"
#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "RecycledIDContainer.inl"
#include "au/GameEffects/Requirements/PlayerHasGreatPerson.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bd7b0
void PlayerHasGreatPerson::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bda60
// Linux XP2 RVA 0x23bdb30
PlayerHasGreatPerson::~PlayerHasGreatPerson() {
    m_OnGreatPersonCreated.Unsubscribe();
    m_OnGreatPersonActivated.Unsubscribe();
    m_OnUnitRetreated.Unsubscribe();
    m_OnUnitDestroyed.Unsubscribe();
}

// Linux XP2 RVA 0x23bd7a0
const char* PlayerHasGreatPerson::GetTypeName() {
    return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON";
}

// Linux XP2 RVA 0x23bd7c0
bool PlayerHasGreatPerson::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    m_eGreatPerson = GameCore::GreatPersonIndividualTypes(arguments.GetDefinitionIndex(
        "GreatPersonIndividual", GameCore::Definitions::GetGreatPersonIndividualDefinitions(), UINT32_MAX));

    auto& signals = parameters.GameEffects.GetSignals();
    m_OnGreatPersonCreated = signals.OnGreatPersonCreated.Subscribe(
        // Linux XP2 RVA 0x2414320
        [this](GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes,
               GameCore::YieldTypes, int) {
            OnUnitChanged(unit);
        });
    m_OnGreatPersonActivated = signals.OnGreatPersonActivated.Subscribe(
        // Linux XP2 RVA 0x2414400
        [this](GameCore::Unit::Instance * unit, GameCore::GreatPersonIndividualTypes) {
            OnUnitChanged(unit);
        });
    m_OnUnitRetreated = signals.OnUnitRetreated.Subscribe(
        // Linux XP2 RVA 0x24144e0
        [this](GameCore::Unit::Instance * unit) {
            OnUnitChanged(unit);
        });
    m_OnUnitDestroyed = signals.OnUnitDestroyed.Subscribe(
        // Linux XP2 RVA 0x24145c0
        [this](GameCore::Unit::Instance * unit) {
            OnUnitChanged(unit);
        });
    return true;
}

// Linux XP2 RVA 0x23bdcc0
void PlayerHasGreatPerson::OnUnitChanged(GameCore::Unit::Instance * unit) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (!context) return;
    const auto* player = context->GetPlayer();
    if (!player) return;
    if (unit->GetOwner() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x23bdb50
RequirementState PlayerHasGreatPerson::Test() {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (!context) return RequirementState::NotMet;
    const auto* player = context->GetPlayer();
    if (!player) return RequirementState::NotMet;
    for (auto unit = player->GetUnits().Begin(); unit != player->GetUnits().End(); ++unit) {
        if (!unit->IsGreatPerson() || unit->IsDelayedDeath()) continue;
        const auto person = unit->GetGreatPerson();
        const auto* type = GameCore::Definitions::GetGreatPersonClassDefinitions().Find(
            static_cast<unsigned>(m_eGreatPerson));
        const auto individual = person.GetIndividual();
        if (static_cast<unsigned>(individual) == type->GetCollectionIndex()) return RequirementState::Met;
    }
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPerson>> autoregPlayerHasGreatPerson;
}

#ifdef _WIN32
#include "GameEffects/Requirements/PlayerHasGreatPersonClass.inl"
#endif
