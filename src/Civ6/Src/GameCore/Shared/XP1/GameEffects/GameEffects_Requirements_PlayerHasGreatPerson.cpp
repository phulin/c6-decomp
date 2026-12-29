#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.parts/ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerHasGreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.parts/GreatPerson.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasGreatPerson>> autoregPlayerHasGreatPerson;
}

#ifdef _WIN32
#include "Reconstruction/src/GameEffects/Requirements/PlayerHasGreatPersonClass.inl"
#endif
