#pragma once

#include "GameEffects/Factories/Factory.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/ArgumentDefinition.hpp"

#include <algorithm>

namespace GameEffects::Factories {

template<class Requirement>
class RequirementFactory : public IRequirementFactory {
public:
    // Linux XP2 template RequirementFactory.RequirementFactory
    RequirementFactory() = default;

    // Linux XP2 template RequirementFactory.Destroy
    ~RequirementFactory() override = default;

    // Linux XP2 template RequirementFactory.GetTypeName
    const char* GetTypeName() const override { return Requirement::GetTypeName(); }

    // Linux XP2 template RequirementFactory.GetTypeInfo
    void GetTypeInfo(TypeInfo& info) const override { Requirement::GetTypeInfo(info); }

    // Linux XP2 template RequirementFactory.Create
    RequirementReference Create(const RequirementParameters& parameters) override {
        return CreateInitialized<Requirement>(parameters);
    }

    // Linux XP2 template RequirementFactory.ExtendArguments
    bool ExtendArguments(RequirementDefinitionReference& definition) const override {
        TypeInfo info;
        Requirement::GetTypeInfo(info);
        auto& arguments = definition->EditArguments();
        bool changed = false;
        for (const auto& argument : info.GetArguments()) {
            if (!argument.HasDefaultValue()) continue;
            // Linux XP2 template RequirementFactory.MatchesName
            const auto matches = [&argument](const ArgumentDefinition& existing) {
                return existing.name == argument.GetName();
            };
            if (std::none_of(arguments.begin(), arguments.end(), matches)) {
                arguments.emplace_back(argument.GetName(), argument.GetDefaultValue());
                changed = true;
            }
        }
        return changed;
    }

    // Linux XP2 template RequirementFactory.ValidateDefinition
    ValidateDefinitionResult ValidateDefinition(const RequirementDefinitionReference& definition) const override {
        if (!definition) return ValidateDefinitionResult::UnknownError;
        const auto type = GameCore::Utilities::MakeHash(Requirement::GetTypeName());
        return definition->GetTypeId() == type ? ValidateDefinitionResult::Valid
                                               : ValidateDefinitionResult::UnknownError;
    }
};

} // namespace GameEffects::Factories
