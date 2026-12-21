#include "GameEffects/Validation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x233d5b0
Validation::Validation(GameEffects::Instance & gameEffects) : m_GameEffects(gameEffects) {}

// Linux XP2 RVA 0x233d5c0
Validation::~Validation() = default;

// Linux XP2 RVA 0x2328ad0
void Validation::PreInit_Database_CheckDynamicModifiers() {
    auto * database = GameCore::Context::Globals::GetContext()->GetGameplayDatabase();
    using Query = std::unique_ptr<Database::IDatabaseQuery1>;
    Query modifierTypes(database->Query(
        "SELECT ModifierType from DynamicModifiers where ModifierType not in (select Type from Types)", -1));
    Query collectionTypes(database->Query(
        "SELECT CollectionType  from DynamicModifiers where CollectionType not in (select Type from Types)", -1));
    Query effectTypes(database->Query(
        "SELECT EffectType from DynamicModifiers where EffectType not in (select Type from Types)", -1));

    // Linux XP2 RVA 0x233d5d0
    const auto checkMissing = [](Query & query) {
        if (query) {
            while (query->Step()) {
                GameEffects::Logging::TypeNotInTypesTable(std::string(query->GetText(0)));
            }
            query->Reset();
        }
    };
    checkMissing(modifierTypes);
    checkMissing(collectionTypes);
    checkMissing(effectTypes);

    Query modifierKinds(database->Query(
        "select ModifierType from DynamicModifiers inner join Types on Types.Type = DynamicModifiers.ModifierType where Types.Kind <> 'KIND_MODIFIER'", -1));
    Query collectionKinds(database->Query(
        "select CollectionType from DynamicModifiers inner join Types on Types.Type = DynamicModifiers.CollectionType where Types.Kind <> 'KIND_COLLECTION'", -1));
    Query effectKinds(database->Query(
        "select EffectType from DynamicModifiers inner join Types on Types.Type = DynamicModifiers.EffectType where Types.Kind <> 'KIND_EFFECT'", -1));

    // Linux XP2 RVA 0x233d680
    const auto checkKind = [](Query & query, const char * expected) {
        if (query) {
            while (query->Step()) {
                GameEffects::Logging::TypeIsNotExpectedKind(std::string(query->GetText(0)), expected);
            }
            query->Reset();
        }
    };
    checkKind(modifierTypes, "KIND_MODIFIER");
    checkKind(collectionTypes, "KIND_COLLECTION");
    checkKind(effectTypes, "KIND_EFFECT");
}

} // namespace GameEffects
