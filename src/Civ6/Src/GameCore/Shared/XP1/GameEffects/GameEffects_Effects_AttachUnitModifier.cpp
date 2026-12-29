#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AttachUnitModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Reconstruction/src/GameCore/Unit/ArchivedOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_CombatResults.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AttachUnitModifier>> autoregAttachUnitModifier;
}
