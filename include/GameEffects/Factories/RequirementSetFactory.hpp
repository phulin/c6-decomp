#pragma once

#include "GameEffects/Factories/Factory.hpp"
#include "GameEffects/IRequirementSetDefinition.hpp"
#include "GameEffects/IRequirementSetFactory.hpp"

namespace GameEffects::Factories {

template<class RequirementSet>
class RequirementSetFactory : public IRequirementSetFactory {
public:
    // Linux XP2 template RequirementSetFactory.RequirementSetFactory
    RequirementSetFactory() = default;

    // Linux XP2 template RequirementSetFactory.Destroy
    ~RequirementSetFactory() override = default;

    // Linux XP2 template RequirementSetFactory.GetTypeName
    const char* GetTypeName() const override { return RequirementSet::GetTypeName(); }

    // Linux XP2 template RequirementSetFactory.GetTypeInfo
    void GetTypeInfo(TypeInfo& info) const override { RequirementSet::GetTypeInfo(info); }

    // Linux XP2 template RequirementSetFactory.Create
    RequirementSetReference Create(const RequirementSetParameters& parameters) override {
        return CreateInitialized<RequirementSet>(parameters);
    }

    // Linux XP2 template RequirementSetFactory.ValidateDefinition
    ValidateDefinitionResult ValidateDefinition(const RequirementSetDefinitionReference& definition) const override {
        if (!definition) return ValidateDefinitionResult::UnknownError;
        const auto type = GameCore::Utilities::MakeHash(RequirementSet::GetTypeName());
        return definition->GetTypeId() == type ? ValidateDefinitionResult::Valid
                                               : ValidateDefinitionResult::UnknownError;
    }
};

} // namespace GameEffects::Factories
