#include "GameEffects/TextProvider.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"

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

} // namespace GameEffects
