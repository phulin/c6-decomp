#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include <memory>

namespace GameEffects::Factories {

// Linux XP2 template EffectFactory.EffectFactory
template<class EffectType>
EffectFactory<EffectType>::EffectFactory()
    : m_TypeId(GameCore::Utilities::MakeHash(EffectType::GetTypeName())) {}

// Linux XP2 template EffectFactory.Destroy
template<class EffectType>
EffectFactory<EffectType>::~EffectFactory() = default;

// Linux XP2 template EffectFactory.GetTypeId
template<class EffectType>
EffectTypeId EffectFactory<EffectType>::GetTypeId() const { return m_TypeId; }

// Linux XP2 template EffectFactory.GetTypeName
template<class EffectType>
const char* EffectFactory<EffectType>::GetTypeName() const {
    return EffectType::GetTypeName();
}

// Linux XP2 template EffectFactory.GetTypeInfo
template<class EffectType>
void EffectFactory<EffectType>::GetTypeInfo(TypeInfo& info) const {
    EffectType::GetTypeInfo(info);
}

// Linux XP2 template EffectFactory.GetSupportsRemove
template<class EffectType>
bool EffectFactory<EffectType>::GetSupportsRemove() const { return true; }

// Linux XP2 template EffectFactory.Create
template<class EffectType>
ModifierEffectReference EffectFactory<EffectType>::Create(const EffectParameters& parameters) {
    Memory::Allocator<EffectType> allocator;
    auto effect = std::allocate_shared<EffectType>(allocator);
    if (!effect || !effect->Initialize(parameters)) return {};
    return effect;
}

// Linux XP2 template EffectFactory.ValidateDefinition
template<class EffectType>
ValidateDefinitionResult EffectFactory<EffectType>::ValidateDefinition(
    const ModifierDefinitionReference& definition) {
    if (!definition) return ValidateDefinitionResult::MissingDefinition;
    return ValidateDefinitionResult::Valid;
}

} // namespace GameEffects::Factories
