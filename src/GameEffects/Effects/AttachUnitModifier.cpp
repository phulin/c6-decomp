#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameCore/Combat/Results.inl"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/ArchivedOwner.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/Objects/CombatResults.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AttachUnitModifier.cpp.h"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ab6f0
const char * AttachUnitModifier::GetTypeName() { return "EFFECT_ATTACH_UNIT_MODIFIER"; }

// Linux XP2 RVA 0x23ab700
void AttachUnitModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.CommonName("Attach Unit Modifier");
    info.Description("Attach a modifier of the specified ID to the object.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType(::GameEffects::ArgumentTypes::TEXT)
        .IsRequired();
}

// Linux XP2 RVA 0x23ab750
bool AttachUnitModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor processor(parameters);
    m_pGameEffects = &parameters.GameEffects;
    m_Owner = parameters.Owner;
    m_ModifierId = processor.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23ab8a0
bool AttachUnitModifier::Apply(const GameEffects::ModifierObjectReference & object, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    GameEffects::ModifierObjectReference target;
    const auto * unitInterface = object->TryQueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface != nullptr) {
        target = GameEffects::MakeObject(unitInterface->GetUnit());
    } else {
        const auto * playerInterface = m_Owner->TryQueryInterface<GameEffects::IPlayerInterface>();
        const auto * combatResultsInterface = object->TryQueryInterface<GameEffects::ICombatResultsInterface>();
        if (playerInterface != nullptr && combatResultsInterface != nullptr) {
            const GameCore::PlayerTypes owner = playerInterface->GetPlayerId();
            const GameCore::Combat::Results * results = combatResultsInterface->GetCombatResults();
            GameCore::Unit::Instance * unit = results->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
            GameCore::Unit::Instance * defender = results->GetUnit(GameCore::Combat::MEMBER_DEFENDER);
            if (unit != nullptr && unit->GetOwner() == owner) {
                target = GameEffects::MakeObject(unit);
            } else if (defender != nullptr && defender->GetOwner() == owner) {
                target = GameEffects::MakeObject(defender);
            }
        }
    }

    if (!target) {
        return false;
    }

    const GameEffects::AttachModifierResult result =
        m_pGameEffects->GetModifierSystem().AttachModifier(target, m_ModifierId, true);
    return result.Code == GameEffects::AttachModifierResultCode::Success;
}

// Linux XP2 RVA 0x23aba50
bool AttachUnitModifier::Remove(const GameEffects::ModifierObjectReference & object, int) {
    if (m_pGameEffects == nullptr) {
        return false;
    }

    GameEffects::ModifierObjectReference target;
    const auto * unitInterface = object->TryQueryInterface<GameEffects::IUnitInterface>();
    if (unitInterface != nullptr) {
        target = GameEffects::MakeObject(unitInterface->GetUnit());
    } else {
        const auto * playerInterface = m_Owner->TryQueryInterface<GameEffects::IPlayerInterface>();
        const auto * combatResultsInterface = object->TryQueryInterface<GameEffects::ICombatResultsInterface>();
        if (playerInterface != nullptr && combatResultsInterface != nullptr) {
            const GameCore::PlayerTypes owner = playerInterface->GetPlayerId();
            const GameCore::Combat::Results * results = combatResultsInterface->GetCombatResults();
            GameCore::Unit::Instance * unit = results->GetUnit(GameCore::Combat::MEMBER_ATTACKER);
            GameCore::Unit::Instance * defender = results->GetUnit(GameCore::Combat::MEMBER_DEFENDER);
            if (unit != nullptr && unit->GetOwner() == owner) {
                target = GameEffects::MakeObject(unit);
            } else if (defender != nullptr && defender->GetOwner() == owner) {
                target = GameEffects::MakeObject(defender);
            }
        }
    }

    if (target) {
        GameEffects::ModifierReferenceList modifiers =
            m_pGameEffects->GetModifierSystem().GetModifiersOwnedBy(target);
        const auto modifier = std::find_if(modifiers.begin(), modifiers.end(), [this](const GameEffects::ModifierReference & candidate) {
            return candidate->GetDefinition()->GetId() == m_ModifierId;
        });
        if (modifier != modifiers.end()) {
            m_pGameEffects->GetModifierSystem().ClearModifier(*modifier);
            return true;
        }
    }
    return false;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>> autoregAttachUnitModifier;
}
