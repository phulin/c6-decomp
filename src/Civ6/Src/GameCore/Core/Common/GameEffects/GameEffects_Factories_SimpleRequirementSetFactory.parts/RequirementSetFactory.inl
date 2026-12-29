#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementSetFactory.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.h"

#include <memory>

namespace GameEffects::Factories {

// Linux XP2 template RequirementSetFactory.RequirementSetFactory
// Defaulted at its first declaration for value initialization.

// Linux XP2 template RequirementSetFactory.Destroy
template<class RequirementSet>
RequirementSetFactory<RequirementSet>::~RequirementSetFactory() = default;

// Linux XP2 template RequirementSetFactory.GetTypeName
template<class RequirementSet>
const char* RequirementSetFactory<RequirementSet>::GetTypeName() const {
    return RequirementSet::GetTypeName();
}

// Linux XP2 template RequirementSetFactory.GetTypeInfo
template<class RequirementSet>
void RequirementSetFactory<RequirementSet>::GetTypeInfo(TypeInfo& info) const {
    RequirementSet::GetTypeInfo(info);
}

// Linux XP2 template RequirementSetFactory.Create
template<class RequirementSet>
RequirementSetReference RequirementSetFactory<RequirementSet>::Create(const RequirementSetParameters& parameters) {
    Memory::Allocator<RequirementSet> alloc;
    auto requirementSet = std::allocate_shared<RequirementSet>(alloc);
    if (!requirementSet || !requirementSet->Initialize(parameters)) return {};
    return requirementSet;
}

// Linux XP2 template RequirementSetFactory.ValidateDefinition
template<class RequirementSet>
ValidateDefinitionResult RequirementSetFactory<RequirementSet>::ValidateDefinition(
    const RequirementSetDefinitionReference& definition) const {
    if (definition) {
        const auto type = GameCore::Utilities::MakeHash(RequirementSet::GetTypeName());
        if (definition->GetTypeId() == type) return ValidateDefinitionResult::Valid;
    }
    return ValidateDefinitionResult::UnknownError;
}

} // namespace GameEffects::Factories
