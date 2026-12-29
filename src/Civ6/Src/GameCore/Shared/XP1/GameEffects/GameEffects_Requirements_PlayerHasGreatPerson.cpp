#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasGreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPerson>> autoregPlayerHasGreatPerson;
}

#ifdef _WIN32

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

namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPersonClass>> autoregPlayerHasGreatPersonClass;
}

#endif
