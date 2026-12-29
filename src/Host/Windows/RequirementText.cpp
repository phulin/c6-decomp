#include "FixedPointT.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/TextProvider.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameEffects/IRequirement.hpp"
#include "GameEffects/IRequirementDefinition.hpp"
#include "GameEffects/RequirementSystem.hpp"

namespace GameEffects {

LocalizedString TextProvider::GetRequirementText(RequirementId id, const std::string& key) const {
    auto text = Localization::Lookup(key.c_str());
    auto definition = m_GameEffects.GetRequirementSystem().GetRequirementDefinition(id);
    if (definition) PushKnownArguments(definition, text, nullptr);
    else Logging::CannotFindModifierDefinition(id);
    return text;
}

LocalizedString TextProvider::GetRequirementText(RequirementReference requirement, const std::string& key) const {
    auto text = Localization::Lookup(key.c_str());
    PushKnownArguments(requirement->GetDefinition(), text, requirement->GetContext());
    requirement->PushTextArguments(text);
    return text;
}

void TextProvider::PushKnownArguments(const RequirementDefinitionReference& definition,
                                      LocalizedString& str,
                                      const ModifierObjectReference& owner) const {
    if (!definition) return;

    const auto& arguments = definition->GetArguments();
    ArgumentProcessor processor(arguments, owner);
    for (const auto& arg : arguments) {
        const auto lexicalType = LexicalConversion::GetLexicalType(arg.Value);
        switch (lexicalType) {
        case LexicalConversion::LexicalType::Integer:
        case LexicalConversion::LexicalType::Real: {
            const auto value = processor.GetNumericValue(arg.Name.c_str(), ArgumentNumeric(0));
            str << value.AsFloat();
            break;
        }
        default:
            str << arg.Value.c_str();
            break;
        }
        str.NameArgument(str.GetArgumentCount(), arg.Name.c_str());
    }
}

} // namespace GameEffects
