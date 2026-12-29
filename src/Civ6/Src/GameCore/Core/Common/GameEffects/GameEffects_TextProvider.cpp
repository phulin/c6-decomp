#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Reconstruction/inc/GameEffects/LexicalConversion/Functions.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233ba90
std::string TextProvider::GetTextKeyByContext(
    ModifierId modifierId, const std::string& context) const {
    std::string text_key;
    auto* pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    if (pDB) {
        Database::QueryPtr query(pDB->Query(
            "SELECT Text from ModifierStrings where ModifierId = ? and Context = ? LIMIT 1", -1));
        if (query) {
            query->BindText(1, modifierId.c_str(), -1);
            query->BindText(2, context.c_str(), -1);
            if (query->Step()) text_key = query->GetText(0);
            query->Reset();
        }
    }
    return text_key;
}

// Linux XP2 RVA 0x233bf40
std::string TextProvider::GetRequirementTextKeyByContext(
    RequirementId requirementId, const std::string& context) const {
    std::string text_key;
    auto* pDB = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    if (pDB) {
        Database::QueryPtr query(pDB->Query(
            "SELECT Text from RequirementStrings where RequirementId = ? and Context = ? LIMIT 1", -1));
        if (query) {
            query->BindText(1, requirementId.c_str(), -1);
            query->BindText(2, context.c_str(), -1);
            if (query->Step()) text_key = query->GetText(0);
            query->Reset();
        }
    }
    return text_key;
}

// Linux XP2 RVA 0x233c7b0
LocalizedString TextProvider::GetTextByContext(ModifierReference modifier, const std::string& context,
                                               ModifierObjectReference subject) const {
    return GetText(modifier, GetTextKeyByContext(modifier->GetDefinition()->GetId(), context), subject);
}

// Linux XP2 RVA 0x233bbb0
LocalizedString TextProvider::GetText(ModifierReference modifier, const std::string& key,
                                      ModifierObjectReference subject) const {
    LocalizedString str = Localization::Lookup(key.c_str());
    PushKnownArguments(modifier->GetDefinition(), str, modifier->GetOwner());
    modifier->PushTextArguments(str, subject);
    return str;
}

// Linux XP2 RVA 0x233bc70
LocalizedString TextProvider::GetSummary(ModifierId modifierId) const {
    const std::string key = GetTextKeyByContext(modifierId, "Summary");
    return GetText(modifierId, key);
}

// Linux XP2 RVA 0x233bd70
LocalizedString TextProvider::GetText(ModifierId modifierId, const std::string& key) const {
    LocalizedString str = Localization::Lookup(key.c_str());
    const auto definition = m_GameEffects.GetModifierSystem().GetModifierDefinition(modifierId);
    if (definition) PushKnownArguments(definition, str, nullptr);
    else Logging::CannotFindModifierDefinition(modifierId);
    return str;
}

// Linux XP2 RVA 0x233c460
void TextProvider::PushKnownArguments(const ModifierDefinitionReference& definition,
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

namespace GameEffects {

TextProvider::TextProvider(Instance& gameEffects) : m_GameEffects(gameEffects) {}

} // namespace GameEffects

#ifdef _MSC_VER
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
#endif
