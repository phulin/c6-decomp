#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_DynamicModifierFactory.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include <algorithm>

namespace GameEffects::Factories {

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
    bool changed = false;
    if (m_EffectFactory) {
        GameEffects::TypeInfo typeInfo;
        m_EffectFactory->GetTypeInfo(typeInfo);

        auto& arguments = definition->EditArguments();
        for (const auto& typeArgument : typeInfo.GetArguments()) {
            if (!typeArgument.HasDefaultValue()) continue;

            const auto existing = std::find_if(arguments.begin(), arguments.end(),
                // Linux XP2 RVA 0x23f9180
                [&typeArgument](const GameEffects::ArgumentDefinition& argument) {
                    return argument.Name == typeArgument.GetName();
                });
            if (existing != arguments.end()) continue;

            arguments.emplace_back(typeArgument.GetName(), typeArgument.GetDefaultValue());
            changed = true;
        }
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

} // namespace GameEffects::Factories

namespace GameEffects::Factories {

DynamicModifierFactory::DynamicModifierFactory(GameEffects::Instance& gameEffects,
        GameEffects::IModifierCollectionFactory* collectionFactory,
        GameEffects::IModifierEffectFactory* effectFactory)
    : m_GameEffects(gameEffects), m_CollectionFactory(collectionFactory), m_EffectFactory(effectFactory) {}

} // namespace GameEffects::Factories
