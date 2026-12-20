#pragma once

#include "GameEffects/Factories/RequirementFactory.hpp"
#include "GameEffects/Factories/Factory.inl"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

#include <algorithm>

namespace GameEffects::Factories {

// Linux XP2 template RequirementFactory.RequirementFactory
template<class Requirement>
RequirementFactory<Requirement>::RequirementFactory() = default;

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
    return CreateInitialized<Requirement>(parameters);
}

// Linux XP2 template RequirementFactory.ExtendArguments
template<class Requirement>
bool RequirementFactory<Requirement>::ExtendArguments(RequirementDefinitionReference& definition) const {
    TypeInfo info;
    Requirement::GetTypeInfo(info);
    auto& arguments = definition->EditArguments();
    bool changed = false;
    for (const auto& argument : info.GetArguments()) {
        if (!argument.HasDefaultValue()) continue;
        // Linux XP2 template RequirementFactory.MatchesName
        const auto matches = [&argument](const ArgumentDefinition& existing) {
            return existing.Name == argument.GetName();
        };
        if (std::none_of(arguments.begin(), arguments.end(), matches)) {
            arguments.emplace_back(argument.GetName(), argument.GetDefaultValue());
            changed = true;
        }
    }
    return changed;
}

// Linux XP2 template RequirementFactory.ValidateDefinition
template<class Requirement>
ValidateDefinitionResult RequirementFactory<Requirement>::ValidateDefinition(
    const RequirementDefinitionReference& definition) const {
    if (!definition) return ValidateDefinitionResult::UnknownError;
    const auto type = GameCore::Utilities::MakeHash(Requirement::GetTypeName());
    return definition->GetTypeId() == type ? ValidateDefinitionResult::Valid
                                           : ValidateDefinitionResult::UnknownError;
}

} // namespace GameEffects::Factories
