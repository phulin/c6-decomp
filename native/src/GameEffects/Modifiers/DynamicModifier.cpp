#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifierDummy_t.hpp"
#include "GameEffects/Modifiers/TrackedSubject.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x2333610
void GameEffects::Modifiers::DynamicModifier::CheckIntegrity() const {
}

namespace GameEffects::Modifiers {

// Linux XP2 RVA 0x23345f0
void DynamicModifier::Disable() { m_IsDisabled.edit() = true; }

// Linux XP2 RVA 0x241bd40
FAutoArchive & DynamicModifier::GetAutoArchive() { return m_syncArchive; }

} // namespace GameEffects::Modifiers
