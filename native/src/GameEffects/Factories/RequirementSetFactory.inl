#pragma once

#include "GameEffects/Factories/RequirementSetFactory.hpp"
#include "GameEffects/Factories/Factory.inl"
#include "GameEffects/IRequirementSetDefinition.hpp"

namespace GameEffects::Factories {

// Linux XP2 template RequirementSetFactory.RequirementSetFactory
template<class RequirementSet>
RequirementSetFactory<RequirementSet>::RequirementSetFactory() = default;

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
    return CreateInitialized<RequirementSet>(parameters);
}

// Linux XP2 template RequirementSetFactory.ValidateDefinition
template<class RequirementSet>
ValidateDefinitionResult RequirementSetFactory<RequirementSet>::ValidateDefinition(
    const RequirementSetDefinitionReference& definition) const {
    if (!definition) return ValidateDefinitionResult::UnknownError;
    const auto type = GameCore::Utilities::MakeHash(RequirementSet::GetTypeName());
    return definition->GetTypeId() == type ? ValidateDefinitionResult::Valid
                                           : ValidateDefinitionResult::UnknownError;
}

} // namespace GameEffects::Factories
