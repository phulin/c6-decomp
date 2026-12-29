#pragma once

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include <memory>
#include <algorithm>

namespace GameEffects::Factories {

// Linux XP2 template RequirementFactory.RequirementFactory
// Defaulted at its first declaration for value initialization.

// Linux XP2 template RequirementFactory.Destroy
template<class Requirement>
RequirementFactory<Requirement>::~RequirementFactory() = default;

// Linux XP2 template RequirementFactory.GetTypeName
template<class Requirement>
const char* RequirementFactory<Requirement>::GetTypeName() const {
    return Requirement::GetTypeName();
}

// Linux XP2 template RequirementFactory.GetTypeInfo
template<class Requirement>
void RequirementFactory<Requirement>::GetTypeInfo(TypeInfo& info) const {
    Requirement::GetTypeInfo(info);
}

// Linux XP2 template RequirementFactory.Create
template<class Requirement>
RequirementReference RequirementFactory<Requirement>::Create(const RequirementParameters& parameters) {
    Memory::Allocator<Requirement> alloc;
    auto requirement = std::allocate_shared<Requirement>(alloc);
    if (!requirement || !requirement->Initialize(parameters)) return {};
    return requirement;
}

// Linux XP2 template RequirementFactory.ExtendArguments
template<class Requirement>
bool RequirementFactory<Requirement>::ExtendArguments(RequirementDefinitionReference& definition) const {
    bool changed = false;
    TypeInfo info;
    Requirement::GetTypeInfo(info);
    auto& arguments = definition->EditArguments();
    for (const auto& argument : info.GetArguments()) {
        if (argument.HasDefaultValue()) {
            // Linux XP2 template RequirementFactory.MatchesName
            const auto it = std::find_if(arguments.begin(), arguments.end(),
                [&argument](const ArgumentDefinition& existing) {
                    return existing.Name == argument.GetName();
                });
            if (it == arguments.end()) {
                arguments.emplace_back(argument.GetName(), argument.GetDefaultValue());
                changed = true;
            }
        }
    }
    return changed;
}

// Linux XP2 template RequirementFactory.ValidateDefinition
template<class Requirement>
ValidateDefinitionResult RequirementFactory<Requirement>::ValidateDefinition(
    const RequirementDefinitionReference& definition) const {
    if (definition) {
        const auto type = GameCore::Utilities::MakeHash(Requirement::GetTypeName());
        if (definition->GetTypeId() == type) return ValidateDefinitionResult::Valid;
    }
    return ValidateDefinitionResult::UnknownError;
}

} // namespace GameEffects::Factories
