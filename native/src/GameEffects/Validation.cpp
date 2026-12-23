#include "GameEffects/Validation.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IDistrictInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierFactory.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IRequirement.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/ModifierLibrary.hpp"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/ObjectPool.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"

#include <sstream>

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
        if (query == nullptr) return;
        bool hasRow = query->Step();
        auto* currentQuery = query.get();
        while (hasRow) {
            GameEffects::Logging::TypeNotInTypesTable(std::string(currentQuery->GetText(0)));
            hasRow = query->Step();
            currentQuery = query.get();
        }
        currentQuery->Reset();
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
        if (query == nullptr) return;
        bool hasRow = query->Step();
        auto* currentQuery = query.get();
        while (hasRow) {
            GameEffects::Logging::TypeIsNotExpectedKind(std::string(currentQuery->GetText(0)), expected);
            hasRow = query->Step();
            currentQuery = query.get();
        }
        currentQuery->Reset();
    };
    checkKind(modifierTypes, "KIND_MODIFIER");
    checkKind(collectionTypes, "KIND_COLLECTION");
    checkKind(effectTypes, "KIND_EFFECT");
}

// Linux XP2 RVA 0x2328db0
void Validation::PostInit_CheckCachedModifierDefinitions() {
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal)
        Logging::LogMessage("Checking Cached Modifier Definitions...");
    auto& system = m_GameEffects.GetModifierSystem();
    auto& library = system.GetLibrary();
    const auto definitions = system.GetModifierDefinitions();
    for (const auto& definition : definitions) {
        auto factory = library.GetModifierFactoryByType(definition->GetTypeId());
        const auto result = factory ? factory->ValidateDefinition(definition) : ValidateDefinitionResult::NotSupported;
        if (result == ValidateDefinitionResult::Valid) {
            std::stringstream text;
            text << "Modifier <" << definition->GetId() << "> is valid.";
            if (Logging::GetLogPriority() >= Logging::LogPriority::Detailed)
                Logging::LogMessage(text.str());
            continue;
        }
        std::string reason;
        if (result == ValidateDefinitionResult::NotSupported) {
            reason.assign("Cannot find modifier type in DynamicModifiers.");
        } else {
            if (result != ValidateDefinitionResult::InvalidArguments)
                reason.assign("Unknown");
            else
                reason.assign("Invalid Arguments");
        }
        Logging::ModifierIsInvalid(definition, reason);
    }
    if (static_cast<int>(Logging::GetLogPriority()) > 1)
        Logging::LogMessage("Finished Checking.");
}

// Linux XP2 RVA 0x233d790
int Validation::Check_NoCityReferences(GameCore::City::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() < Logging::LogPriority::Detailed) return count;
    auto& objects = GameEffects::GetObjectPool()->GetObjects();
    for (const auto& entry : objects) {
        auto object = std::get<1>(entry).lock();
        if (object) {
            auto* city = object->TryQueryInterface<ICityInterface>();
            if (city && city->GetCity() == target) {
                if (count == 0) Logging::LogWarning("There are outstanding references to this city!");
                LogAllReferences(object);
                ++count;
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233d8d0
void Validation::LogAllReferences(const GameEffects::ModifierObjectReference& object) {
    Logging::LogMessage(object->ToString());

    auto modifiers = m_GameEffects.GetModifierSystem().GetModifiersReferencing(object);
    if (!modifiers.empty()) {
        Logging::LogMessage("The following modifiers are referencing this object...");
        for (const auto& modifier : modifiers) Logging::LogMessage(modifier->ToString());
    }

    auto requirementSets = m_GameEffects.GetRequirementSystem().GetRequirementSetsReferencing(object);
    if (!requirementSets.empty()) {
        Logging::LogMessage("The following requirement sets are referencing this object...");
        for (const auto& requirementSet : requirementSets) Logging::LogMessage(requirementSet->ToString());
    }

    auto requirements = m_GameEffects.GetRequirementSystem().GetRequirementsReferencing(object);
    if (!requirements.empty()) {
        Logging::LogMessage("The following requirement sets are referencing this object...");
        for (const auto& requirement : requirements) Logging::LogMessage(requirement->ToString());
    }
}

// Linux XP2 RVA 0x233db60
int Validation::Check_NoDistrictReferences(GameCore::District::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() < Logging::LogPriority::Detailed) return count;
    auto& objects = GameEffects::GetObjectPool()->GetObjects();
    for (const auto& entry : objects) {
        auto object = std::get<1>(entry).lock();
        if (object) {
            auto* district = object->TryQueryInterface<IDistrictInterface>();
            if (district && district->GetDistrict() == target) {
                if (count == 0) Logging::LogWarning("There are outstanding references to this district!");
                LogAllReferences(object);
                ++count;
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233dca0
int Validation::Check_NoPlayerReferences(GameCore::Player::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() < Logging::LogPriority::Detailed) return count;
    auto& objects = GameEffects::GetObjectPool()->GetObjects();
    for (const auto& entry : objects) {
        auto object = std::get<1>(entry).lock();
        if (object) {
            auto* player = object->TryQueryInterface<IPlayerInterface>();
            if (player && player->GetPlayer() == target) {
                if (count == 0) Logging::LogWarning("There are outstanding references to this player!");
                LogAllReferences(object);
                ++count;
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233dde0
int Validation::Check_NoUnitReferences(GameCore::Unit::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() < Logging::LogPriority::Detailed) return count;
    auto& objects = GameEffects::GetObjectPool()->GetObjects();
    for (const auto& entry : objects) {
        auto object = std::get<1>(entry).lock();
        if (object) {
            auto* unit = object->TryQueryInterface<IUnitInterface>();
            if (unit && unit->GetUnit() == target) {
                if (count == 0) Logging::LogWarning("There are outstanding references to this unit!");
                LogAllReferences(object);
                ++count;
            }
        }
    }
    return count;
}

} // namespace GameEffects
