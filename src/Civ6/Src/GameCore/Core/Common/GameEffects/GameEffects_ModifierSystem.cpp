#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Reconstruction/inc/FAutoVariableBase.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/EmergencyReference.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_FactoryRepository.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Reconstruction/auto/GameEffects/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IModifierFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Reconstruction/auto/GameEffects/Logging/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfo.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"

namespace GameEffects {

// Linux XP2 RVA 0x2331590
AttachModifierResult::AttachModifierResult(AttachModifierResultCode code) : Code(code) {}

// Linux XP2 RVA 0x23315a0
AttachModifierResult::AttachModifierResult(AttachModifierResultCode code, ModifierReference reference)
    : Code(code), Modifier(reference) {}

} // namespace GameEffects

// Linux XP2 RVA 0x2331500
int GameEffects::ModifierSystem::GetModifierAffectedByCount(
    const GameEffects::ModifierId & id,
    const GameEffects::ModifierObjectReference & subject) const {
    if (subject) {
        std::vector<int> modifiers;
        subject->GetModifiersAffecting(id, modifiers);
        return static_cast<int>(modifiers.size());
    }
    return 0;
}

// Linux XP2 RVA 0x23286b0
void GameEffects::ModifierSystem::DisableAllModifiers() {
    for (const auto& m : m_Modifiers) {
        m.second->Disable();
    }
}

// Linux XP2 RVA 0x2328980
void GameEffects::ModifierSystem::ClearAllModifiers() {
    auto modifiers = std::move(m_Modifiers);
    modifiers.clear();
}

// Linux XP2 RVA 0x232efd0
GameEffects::ModifierSystem::ModifierSystem(GameEffects::Instance& gameEffects)
    : m_GameEffects(gameEffects), m_ModifierLibrary(gameEffects), m_nextModifierId(1) {}

// Linux XP2 RVA 0x232f0a0
void GameEffects::ModifierSystem::AddModifierDefinition(
    GameEffects::ModifierDefinitionReference definition) {
    const auto factory = m_ModifierLibrary.GetModifierFactoryByType(definition->GetTypeId());
    if (factory) factory->ExtendArguments(definition);
    m_ModifierDefinitions.emplace(definition->GetId(), std::move(definition));
}

// Linux XP2 RVA 0x232f120
GameEffects::ModifierDefinitionReferenceList
GameEffects::ModifierSystem::GetModifierDefinitions() const {
    ModifierDefinitionReferenceList list;
    list.reserve(m_ModifierDefinitions.size());
    for (const auto& def : m_ModifierDefinitions) list.push_back(def.second);
    return list;
}

// Linux XP2 RVA 0x232f1e0
GameEffects::ModifierDefinitionReference GameEffects::ModifierSystem::GetModifierDefinition(
    const GameEffects::ModifierId& id) const {
    const auto it = m_ModifierDefinitions.find(id);
    if (it != m_ModifierDefinitions.end()) return it->second;
    GameEffects::Logging::CannotFindModifierDefinition(id);
    return nullptr;
}

// Linux XP2 RVA 0x232f250
bool GameEffects::ModifierSystem::GetDynamicModifierDetails(
    GameEffects::ModifierTypeId modifierTypeId,
    GameEffects::CollectionTypeId& collectionTypeId,
    GameEffects::EffectTypeId& effectTypeId) const {
    const auto& factory = m_ModifierLibrary.GetModifierFactoryByType(modifierTypeId);
    if (factory) {
        collectionTypeId = factory->GetCollectionTypeId();
        effectTypeId = factory->GetEffectTypeId();
        collectionTypeId = collectionTypeId == 0 ? m_CollectionOwnerTypeId : collectionTypeId;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x232f2d0
GameEffects::AttachModifierResult GameEffects::ModifierSystem::AttachModifier(
    const GameEffects::ModifierObjectReference& owner,
    const GameEffects::ModifierId& id, bool bActivate) {
    if (!owner || id.empty())
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::InvalidArguments);
    const auto definition = GetModifierDefinition(id);
    if (!definition)
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnsupportedType);
    return AttachModifier(owner, definition, bActivate);
}

// Linux XP2 RVA 0x232f380
GameEffects::AttachModifierResult GameEffects::ModifierSystem::AttachModifier(
    const GameEffects::ModifierObjectReference& owner,
    const GameEffects::ModifierDefinitionReference& definition, bool activate) {
    if (owner && definition) {
        if (definition->GetOwnerStackLimit()) {
            const int count = GetModifierOwnedByCount(definition->GetId(), owner);
            if (count >= definition->GetOwnerStackLimit())
                return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::StackLimitReached);
        }
        const auto& factory = m_ModifierLibrary.GetModifierFactoryByType(definition->GetTypeId());
        if (factory) {
            auto modifier = factory->Create(owner, definition);
            if (modifier) {
                modifier->SetInstanceId(m_nextModifierId++);
                [[maybe_unused]] const auto inserted = m_Modifiers.emplace(modifier->GetInstanceId(), modifier);
                GameEffects::Logging::AttachingModifier(modifier->ToString(), modifier->GetDefinition(), owner->ToString());
                if (activate) modifier->Activate();
                return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::Success, modifier);
            } else {
                GameEffects::ValidateDefinitionResult valid = factory->ValidateDefinition(definition);
                if (valid == GameEffects::ValidateDefinitionResult::InvalidArguments) {
                    GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Arguments");
                    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::InvalidArguments);
                } else {
                    GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Definition");
                    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
                }
            }
        } else {
            GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Unsupported Type");
            return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnsupportedType);
        }
    }
    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
}

// Linux XP2 RVA 0x232f720
GameEffects::AttachModifierResult GameEffects::ModifierSystem::AttachModifier(
    const GameEffects::ModifierObjectReference& owner,
    const GameEffects::ModifierId& id, GameEffects::ArgumentList extraArguments,
    bool bActivate) {
    if (!owner || id.empty())
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::InvalidArguments);
    const auto definition = GetModifierDefinition(id);
    if (!definition)
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnsupportedType);
    return AttachModifier(owner, definition, extraArguments, bActivate);
}

// Linux XP2 RVA 0x232f810
GameEffects::AttachModifierResult GameEffects::ModifierSystem::AttachModifier(
    const GameEffects::ModifierObjectReference& owner,
    const GameEffects::ModifierDefinitionReference& definition,
    GameEffects::ArgumentList extraArguments, bool bActivate) {
    if (definition) {
        if (extraArguments.size() > 0) {
            GameEffects::Memory::Allocator<GameEffects::IModifierDefinition> alloc;
            std::shared_ptr<GameEffects::SimpleModifierDefinition> extended =
                std::allocate_shared<GameEffects::SimpleModifierDefinition>(alloc, *definition, extraArguments);
            return AttachModifier(owner, extended, bActivate);
        }
        return AttachModifier(owner, definition, bActivate);
    }
    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
}

// Linux XP2 RVA 0x232f920
int GameEffects::ModifierSystem::GetModifierOwnedByCount(
    const GameEffects::ModifierId& id,
    const GameEffects::ModifierObjectReference& owner) const {
    int count = 0;
    if (owner) {
        for (const auto& m : m_Modifiers) {
            const auto& modifier = m.second;
            if (!modifier || modifier->GetDefinition()->GetId() != id) continue;
            const auto& o = modifier->GetOwner();
            if (o && o->Equals(*owner)) ++count;
        }
        return count;
    }
    return count;
}

// Linux XP2 RVA 0x232fa90
GameEffects::AttachModifierResult GameEffects::ModifierSystem::AttachModifierWithState(
    const GameEffects::ModifierObjectReference& owner,
    GameEffects::ModifierDefinitionReference definition,
    GameEffects::ModifierObjectReferenceList subjects,
    GameEffects::ModifierObjectReferenceList trackedObjects,
    GameEffects::ModifierObjectReferenceList ignoredObjects,
    bool bActivate, bool bWasActivated, int instanceId) {
    if (owner && definition) {
        if (definition->GetOwnerStackLimit()) {
            const int count = GetModifierOwnedByCount(definition->GetId(), owner);
            if (count >= definition->GetOwnerStackLimit())
                return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::StackLimitReached);
        }
        const auto& factory = m_ModifierLibrary.GetModifierFactoryByType(definition->GetTypeId());
        if (factory) {
            factory->ExtendArguments(definition);
            auto modifier = factory->Create(owner, definition);
            if (modifier) {
                modifier->SetInstanceId(instanceId);
                [[maybe_unused]] const auto inserted = m_Modifiers.emplace(modifier->GetInstanceId(), modifier);
                GameEffects::Logging::AttachingModifier(modifier->ToString(), modifier->GetDefinition(), owner->ToString());
                modifier->LoadState(std::move(subjects), std::move(trackedObjects),
                                    std::move(ignoredObjects), bActivate, bWasActivated);
                return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::Success, modifier);
            } else {
                GameEffects::ValidateDefinitionResult valid = factory->ValidateDefinition(definition);
                if (valid == GameEffects::ValidateDefinitionResult::InvalidArguments) {
                    GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Arguments");
                    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::InvalidArguments);
                } else {
                    GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Definition");
                    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
                }
            }
        } else {
            GameEffects::Logging::FailedToAttachModifier(
                definition, owner->ToString(), "Cannot find modifier type in DynamicModifiers.");
            return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnsupportedType);
        }
    }
    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
}

// XP2 evaluates the format arguments once more for sizing when timestamps are enabled.
#define LOG_MODIFIER_ERROR(line, ...) do { \
    char szTmp[0x117]; \
    const uint uiMaxBufferSize = sizeof(szTmp); \
    uint uiLen; \
    uint64 globalTimestampEnable = 1; \
    uint64 globalDisplayAssertEnable = 1; \
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable); \
    if (globalTimestampEnable) { \
        Platform::DateTime time; \
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch()); \
        char szTmp2[0x100]; \
        uiLen = Platform::vscprintf_dargs(__VA_ARGS__); \
        const uint uiTimestampLength = Platform::snprintf( \
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", \
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second); \
        uint uiTotalLength = uiLen + uiTimestampLength; \
        const uint uiFullLength = uiTotalLength + 1; \
        if (uiTotalLength > uiMaxBufferSize) { \
            const char* const file = "../../Public/Mac/GameCore/AutoGen/../../../../../Civ6/Src/GameCore/" \
                                     "Core/Common/GameEffects/GameEffects_ModifierSystem.cpp"; \
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(uiFullLength, file, line, 3, 0)); \
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(uiFullLength, file, line, 3, 0)); \
            Platform::memset(szHeapTmp, 0, uiFullLength); \
            Platform::memset(szHeapTmp2, 0, uiFullLength); \
            Platform::snprintf(szHeapTmp, uiTotalLength, __VA_ARGS__); \
            Platform::strncat(szHeapTmp2, szTmp, uiTotalLength); \
            Platform::strncat(szHeapTmp2, szHeapTmp, uiTotalLength); \
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiTotalLength); \
            Platform::Free(szHeapTmp); \
            Platform::Free(szHeapTmp2); \
        } else { \
            Platform::snprintf(szTmp2, sizeof(szTmp2), __VA_ARGS__); \
            Platform::strncat(szTmp, szTmp2, uiMaxBufferSize - uiTimestampLength); \
            Platform::LogEvent(L"net_message_debug.log", szTmp, \
                               uiTotalLength < uiMaxBufferSize ? uiTotalLength : uiMaxBufferSize); \
        } \
    } else { \
        uiLen = Platform::snprintf(szTmp, uiMaxBufferSize, __VA_ARGS__); \
        Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen); \
    } \
} while (false)

// Linux XP2 RVA 0x232ffd0
FAutoArchive* GameEffects::ModifierSystem::CreateDynamicModifier(
    FAutoArchiveHeader&, ::Serialization::IStream& archiveData) {
    auto& gameEffects = *GameCore::Context::Globals::GetGame()->GetGameEffects();
    GameEffects::Modifiers::DynamicModifier tempModifier(
        gameEffects, GameEffects::Modifiers::DynamicModifierDummy_t{});
    tempModifier.GetAutoArchive().load(archiveData);
    tempModifier.GetAutoArchive().SetID(0xffffffffu);
    GameEffects::AttachModifierResult result =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().AttachModifierWithState(
        tempModifier.GetOwner(), tempModifier.GetDefinition(), tempModifier.GetSubjects(),
        tempModifier.GetTrackedObjects(), tempModifier.GetIgnoredObjects(), tempModifier.IsActivated(),
        tempModifier.WasActivated(), tempModifier.GetInstanceId());
    if (result.Code != GameEffects::AttachModifierResultCode::Success) {
        LOG_MODIFIER_ERROR(319, "CreateDynamicModifier failed to create modifier! ErrorCode: %i\r\n",
                           static_cast<int>(result.Code));
    }
    if (result.Code == GameEffects::AttachModifierResultCode::Success) {
        return &result.Modifier->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x23306a0
bool GameEffects::ModifierSystem::DestroyDynamicModifier(FAutoArchiveHeader& destroyArchive) {
    GameCore::Player::ComponentID modifierID{destroyArchive.GetID()};
    auto& system = GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem();
    auto modifierRef = system.GetModifier(modifierID.GetID());
    if (!modifierRef) return false;
    modifierRef->Disable();
    GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().ClearModifier(modifierRef);
    return true;
}

// Linux XP2 RVA 0x2330750
GameEffects::ModifierReference GameEffects::ModifierSystem::GetModifier(int modifierID) const {
    const auto it = m_Modifiers.find(modifierID);
    if (it == m_Modifiers.end()) return nullptr;
    return it->second;
}

// Linux XP2 RVA 0x23307b0
void GameEffects::ModifierSystem::ClearModifier(
    const GameEffects::ModifierReference& modifier) {
    if (modifier) ClearModifier(modifier->GetInstanceId());
}

// Linux XP2 RVA 0x23307d0
void GameEffects::ModifierSystem::DynamicModifierDesynced(FAutoVariableBase* desyncedVariable) {
    GameCore::Player::ComponentID modifierID{desyncedVariable->GetOwnerID()};
    GameEffects::ModifierReference modifierRef =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().GetModifier(modifierID.GetID());
    if (!modifierRef) {
        LOG_MODIFIER_ERROR(346, "DynamicModifierDesynced failed to find desynced modifier (%i)\r\n",
                           modifierID.GetID());
    }
    if (modifierRef) {
        GameEffects::ModifierObjectReference owner = modifierRef->GetOwner();
        GameEffects::ModifierDefinitionReference definition = modifierRef->GetDefinition();
        GameEffects::ModifierObjectReferenceList subjects = modifierRef->GetSubjects();
        GameEffects::ModifierObjectReferenceList trackedObjects = modifierRef->GetTrackedObjects();
        GameEffects::ModifierObjectReferenceList ignoredObjects = modifierRef->GetIgnoredObjects();
        bool activated = modifierRef->IsActivated();
        bool wasActivated = modifierRef->WasActivated();
        modifierRef->Disable();
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().ClearModifier(modifierRef);
        modifierRef = nullptr;
        GameEffects::AttachModifierResult result =
            GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().AttachModifierWithState(
                owner, definition, subjects, trackedObjects, ignoredObjects, activated, wasActivated, modifierID.GetID());
        if (result.Code != GameEffects::AttachModifierResultCode::Success) {
            LOG_MODIFIER_ERROR(367, "DynamicModifierDesynced failed to create modifier!\r\n");
        }
    }
}

#undef LOG_MODIFIER_ERROR

// Linux XP2 RVA 0x2330fd0
void GameEffects::ModifierSystem::ClearModifiers(
    const GameEffects::ModifierObjectReference& owner) {
    if (!owner) return;
    std::vector<int> modifiers(owner->GetOwnedModifiers());
    for (int& modifier : modifiers) ClearModifier(modifier);
}

// Linux XP2 RVA 0x2331050
bool GameEffects::ModifierSystem::ClearModifier(int modifierID) {
    const auto it = m_Modifiers.find(modifierID);
    if (it != m_Modifiers.end()) {
        GameEffects::ModifierReference modifier = it->second;
        m_Modifiers.erase(it);
        modifier.reset();
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2331100
GameEffects::ModifierReferenceList GameEffects::ModifierSystem::GetAllModifiers() const {
    ModifierReferenceList modifiers;
    modifiers.reserve(m_Modifiers.size());
    for (const auto& m : m_Modifiers) modifiers.emplace_back(m.second);
    return modifiers;
}

// Linux XP2 RVA 0x2331200
GameEffects::ModifierReferenceList GameEffects::ModifierSystem::GetModifiersAffecting(
    const GameEffects::ModifierObjectReference& subject) const {
    ModifierReferenceList modifiers;
    if (!subject) return modifiers;
    std::vector<int> modifierInstances;
    subject->GetModifiersAffecting(modifierInstances);
    for (int& instance : modifierInstances) modifiers.push_back(GetModifier(instance));
    return modifiers;
}

// Linux XP2 RVA 0x2331310
GameEffects::ModifierReferenceList GameEffects::ModifierSystem::GetModifiersOwnedBy(
    const GameEffects::ModifierObjectReference& owner) const {
    ModifierReferenceList modifiers;
    if (!owner) return modifiers;
    const std::vector<int>& ownedModifierIds = owner->GetOwnedModifiers();
    modifiers.reserve(ownedModifierIds.size());
    for (const int& id : ownedModifierIds) {
        const auto it = m_Modifiers.find(id);
        if (it != m_Modifiers.end()) modifiers.emplace_back(it->second);
    }
    return modifiers;
}

// Linux XP2 RVA 0x2331400
GameEffects::ModifierReferenceList GameEffects::ModifierSystem::GetModifiersReferencing(
    const GameEffects::ModifierObjectReference& object) const {
    ModifierReferenceList modifiers;
    if (!object) return modifiers;
    for (const auto& m : m_Modifiers) {
        const auto& modifier = m.second;
        if (modifier->References(object)) modifiers.push_back(modifier);
    }
    return modifiers;
}

// Linux XP2 RVA 0x2331560
void GameEffects::ModifierSystem::ObjectDestroyed(GameEffects::ModifierObjectReference& object) {
    if (!object) return;
    ClearModifiers(object);
    object->GetOnDestroyed().Dispatch(object);
}
