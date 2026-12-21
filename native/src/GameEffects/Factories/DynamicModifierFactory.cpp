#include "GameEffects/Factories/DynamicModifierFactory.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"

#include <algorithm>

namespace GameEffects::Factories {

// Linux XP2 RVA 0x2327dc0
DynamicModifierFactory::DynamicModifierFactory(GameEffects::Instance& gameEffects,
        GameEffects::IModifierCollectionFactory* collectionFactory,
        GameEffects::IModifierEffectFactory* effectFactory)
    : m_GameEffects(gameEffects), m_CollectionFactory(collectionFactory), m_EffectFactory(effectFactory) {}

// Linux XP2 RVA 0x2327e00
GameEffects::ModifierReference DynamicModifierFactory::Create(
        const GameEffects::ModifierObjectReference& owner,
        const GameEffects::ModifierDefinitionReference& definition) {
    const auto primaryObject = owner->GetPrimaryObject();

    GameEffects::ModifierCollectionReference collection;
    if (m_CollectionFactory) {
        GameEffects::CollectionParameters parameters(m_GameEffects, primaryObject);
        collection = m_CollectionFactory->Create(parameters);
        if (!collection) return {};
    }

    if (m_EffectFactory) {
        GameEffects::EffectParameters parameters(m_GameEffects, definition, primaryObject);
        auto effect = m_EffectFactory->Create(parameters);
        if (effect) {
            using Modifier = GameEffects::Modifiers::DynamicModifier;
            GameEffects::Memory::Allocator<Modifier> allocator;
            return std::allocate_shared<Modifier>(allocator, m_GameEffects, owner, definition, collection, effect);
        }
    }
    return {};
}

// Linux XP2 RVA 0x23280c0
bool DynamicModifierFactory::ExtendArguments(GameEffects::ModifierDefinitionReference& definition) const {
    if (!m_EffectFactory) return false;

    GameEffects::TypeInfo typeInfo;
    m_EffectFactory->GetTypeInfo(typeInfo);

    auto& arguments = definition->EditArguments();
    bool changed = false;
    for (const auto& typeArgument : typeInfo.GetArguments()) {
        if (!typeArgument.HasDefaultValue()) continue;

        const auto existing = std::find_if(arguments.begin(), arguments.end(),
            [&typeArgument](const GameEffects::ArgumentDefinition& argument) {
                return argument.Name == typeArgument.GetName();
            });
        if (existing != arguments.end()) continue;

        arguments.emplace_back(typeArgument.GetName(), typeArgument.GetDefaultValue());
        changed = true;
    }
    return changed;
}

// Linux XP2 RVA 0x2328270
GameEffects::ValidateDefinitionResult DynamicModifierFactory::ValidateDefinition(
        const GameEffects::ModifierDefinitionReference& definition) const {
    return m_EffectFactory ? m_EffectFactory->ValidateDefinition(definition)
                           : GameEffects::ValidateDefinitionResult::NotSupported;
}

// Linux XP2 RVA 0x2328290
GameEffects::CollectionTypeId DynamicModifierFactory::GetCollectionTypeId() const {
    return m_CollectionFactory ? m_CollectionFactory->GetTypeId() : GameEffects::CollectionTypeId{};
}

// Linux XP2 RVA 0x23282b0
GameEffects::EffectTypeId DynamicModifierFactory::GetEffectTypeId() const {
    return m_EffectFactory ? m_EffectFactory->GetTypeId() : GameEffects::EffectTypeId{};
}

// Linux XP2 RVA 0x2430a70
DynamicModifierFactory::~DynamicModifierFactory() = default;

} // namespace GameEffects::Factories
