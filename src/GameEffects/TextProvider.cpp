#include "FixedPointT.inl"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/TextProvider.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/LexicalConversion/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233b940
TextProvider::TextProvider(Instance& gameEffects) : m_GameEffects(gameEffects) {}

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
