#include "GameEffects/ModifierSystem.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"
#include "Serialization/IStream.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x232f040
ModifierSystem::~ModifierSystem() = default;

} // namespace GameEffects

// Linux XP2 RVA 0x232f070
int GameEffects::ModifierSystem::GetNextModifierId() const { return m_nextModifierId; }

// Linux XP2 RVA 0x232f080
void GameEffects::ModifierSystem::SetNextModifierId(int value) { this->m_nextModifierId = value; }

// Linux XP2 RVA 0x232f090
GameEffects::ModifierLibrary & GameEffects::ModifierSystem::GetLibrary() { return m_ModifierLibrary; }

// Linux XP2 RVA 0x2331500
int GameEffects::ModifierSystem::GetModifierAffectedByCount(
    const GameEffects::ModifierId & id,
    const GameEffects::ModifierObjectReference & subject) const {
    if (subject) {
        std::vector<int> modifiers;
        subject->GetModifiersAffecting(id, modifiers);
        return static_cast<int>(modifiers.size());
    }
    return 0;
}
