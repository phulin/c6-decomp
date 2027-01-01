#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Validation.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Logging.h"

#include <sstream>

// XP2 declaration 0x233d5a0
void VerifyGameCoreThread_Impl();

namespace GameEffects {

// Linux XP2 RVA 0x233d5b0
Validation::Validation(GameEffects::Instance & gameEffects) : m_GameEffects(gameEffects) {}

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
                const char* szType = query->GetText(0);
                GameEffects::Logging::TypeNotInTypesTable(std::string(szType));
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
                const char* szType = query->GetText(0);
                GameEffects::Logging::TypeIsNotExpectedKind(std::string(szType), expected);
            }
            query->Reset();
        }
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
    const auto& definitions = system.GetModifierDefinitions();
    for (const auto& definition : definitions) {
        auto result = ValidateDefinitionResult::NotSupported;
        auto factory = library.GetModifierFactoryByType(definition->GetTypeId());
        if (factory) result = factory->ValidateDefinition(definition);
        if (result == ValidateDefinitionResult::Valid) {
            std::stringstream text;
            text << "Modifier <" << definition->GetId() << "> is valid.";
            if (Logging::GetLogPriority() >= Logging::LogPriority::Detailed)
                Logging::LogMessage(text.str());
        } else {
            std::string reason;
            switch (result) {
            case ValidateDefinitionResult::InvalidArguments:
                reason = "Invalid Arguments";
                break;
            case ValidateDefinitionResult::NotSupported:
                reason = "Cannot find modifier type in DynamicModifiers.";
                break;
            default:
                reason = "Unknown";
                break;
            }
            Logging::ModifierIsInvalid(definition, reason);
        }
    }
    if (Logging::GetLogPriority() >= Logging::LogPriority::Normal)
        Logging::LogMessage("Finished Checking.");
}

// Linux XP2 RVA 0x233d790
int Validation::Check_NoCityReferences(GameCore::City::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() >= Logging::LogPriority::Detailed) {
        auto& objects = GameEffects::GetObjectPool()->GetObjects();
        for (const auto& entry : objects) {
            auto object = std::get<1>(entry).lock();
            if (object) {
                auto* city = object->TryQueryInterface<ICityInterface>();
                if (city && city->GetCity() == target) {
                    ++count;
                    if (count == 1) Logging::LogWarning("There are outstanding references to this city!");
                    LogAllReferences(object);
                }
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233db60
int Validation::Check_NoDistrictReferences(GameCore::District::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() >= Logging::LogPriority::Detailed) {
        auto& objects = GameEffects::GetObjectPool()->GetObjects();
        for (const auto& entry : objects) {
            auto object = std::get<1>(entry).lock();
            if (object) {
                auto* district = object->TryQueryInterface<IDistrictInterface>();
                if (district && district->GetDistrict() == target) {
                    ++count;
                    if (count == 1) Logging::LogWarning("There are outstanding references to this district!");
                    LogAllReferences(object);
                }
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233dca0
int Validation::Check_NoPlayerReferences(GameCore::Player::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() >= Logging::LogPriority::Detailed) {
        auto& objects = GameEffects::GetObjectPool()->GetObjects();
        for (const auto& entry : objects) {
            auto object = std::get<1>(entry).lock();
            if (object) {
                auto* player = object->TryQueryInterface<IPlayerInterface>();
                if (player && player->GetPlayer() == target) {
                    ++count;
                    if (count == 1) Logging::LogWarning("There are outstanding references to this player!");
                    LogAllReferences(object);
                }
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233dde0
int Validation::Check_NoUnitReferences(GameCore::Unit::Instance* target) {
    int count = 0;
    if (Logging::GetLogPriority() >= Logging::LogPriority::Detailed) {
        auto& objects = GameEffects::GetObjectPool()->GetObjects();
        for (const auto& entry : objects) {
            auto object = std::get<1>(entry).lock();
            if (object) {
                auto* unit = object->TryQueryInterface<IUnitInterface>();
                if (unit && unit->GetUnit() == target) {
                    ++count;
                    if (count == 1) Logging::LogWarning("There are outstanding references to this unit!");
                    LogAllReferences(object);
                }
            }
        }
    }
    return count;
}

// Linux XP2 RVA 0x233d8d0
void Validation::LogAllReferences(const GameEffects::ModifierObjectReference& object) {
    Logging::LogMessage(object->ToString());

    auto modifiers = m_GameEffects.GetModifierSystem().GetModifiersReferencing(object);
    if (modifiers.size() > 0) {
        Logging::LogMessage("The following modifiers are referencing this object...");
        for (const auto& modifier : modifiers) Logging::LogMessage(modifier->ToString());
    }

    auto& requirementSystem = m_GameEffects.GetRequirementSystem();
    auto requirementSets = requirementSystem.GetRequirementSetsReferencing(object);
    if (requirementSets.size() > 0) {
        Logging::LogMessage("The following requirement sets are referencing this object...");
        for (const auto& requirementSet : requirementSets) Logging::LogMessage(requirementSet->ToString());
    }

    auto requirements = requirementSystem.GetRequirementsReferencing(object);
    if (requirements.size() > 0) {
        Logging::LogMessage("The following requirement sets are referencing this object...");
        for (const auto& requirement : requirements) Logging::LogMessage(requirement->ToString());
    }
}

Validation::~Validation() = default;

} // namespace GameEffects
