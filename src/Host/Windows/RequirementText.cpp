#include "Reconstruction/inc/AutoVariableBodies.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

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
