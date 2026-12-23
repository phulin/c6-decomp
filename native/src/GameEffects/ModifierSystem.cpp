#include "MSVC2012.inl"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ModifierSystem.hpp"
#include "uint.hpp"
#include "uint64.hpp"
#include "FAutoArchive.hpp"
#include "FAutoArchiveHeader.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/AttachModifierResult.hpp"
#include "GameEffects/ArgumentDefinition.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifier.hpp"
#include "GameEffects/IModifierDefinition.hpp"
#include "GameEffects/IModifierFactory.hpp"
#include "GameEffects/IModifierEffect.hpp"
#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Modifiers/DynamicModifierDummy_t.hpp"
#include "GameEffects/SimpleModifierDefinition.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "Localization/String.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "Serialization/IStream.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x232f040
ModifierSystem::~ModifierSystem() = default;

} // namespace GameEffects

// Linux XP2 RVA 0x232f070
int GameEffects::ModifierSystem::GetNextModifierId() const { return m_nextModifierId; }

// Linux XP2 RVA 0x232f080
void GameEffects::ModifierSystem::SetNextModifierId(int value) { this->m_nextModifierId = value; }

// Linux XP2 RVA 0x232f090
GameEffects::ModifierLibrary & GameEffects::ModifierSystem::GetLibrary() { return m_ModifierLibrary; }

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

// Linux XP2 RVA 0x23289b0
void GameEffects::ModifierSystem::ClearAllModifierDefinitions() {
    m_ModifierDefinitions.clear();
}

// Linux XP2 RVA 0x2328cf0
void GameEffects::ModifierSystem::Initialize() {
    m_ModifierLibrary.Initialize();
    m_CollectionOwnerTypeId = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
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
        if (collectionTypeId == 0) collectionTypeId = m_CollectionOwnerTypeId;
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
    if (!owner || !definition)
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
    if (definition->GetOwnerStackLimit() &&
        GetModifierOwnedByCount(definition->GetId(), owner) >= definition->GetOwnerStackLimit())
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::StackLimitReached);

    const auto& factory = m_ModifierLibrary.GetModifierFactoryByType(definition->GetTypeId());
    if (!factory) {
        GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Unsupported Type");
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnsupportedType);
    }

    auto modifier = factory->Create(owner, definition);
    if (!modifier) {
        GameEffects::ValidateDefinitionResult valid = factory->ValidateDefinition(definition);
        if (valid == GameEffects::ValidateDefinitionResult::InvalidArguments) {
            GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Arguments");
        } else {
            GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Definition");
            return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
        }
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::InvalidArguments);
    }

    modifier->SetInstanceId(m_nextModifierId++);
    m_Modifiers.emplace(modifier->GetInstanceId(), modifier);
    GameEffects::Logging::AttachingModifier(modifier->ToString(), modifier->GetDefinition(), owner->ToString());
    if (activate) modifier->Activate();
    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::Success, modifier);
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
    if (!owner) return count;
    for (const auto& m : m_Modifiers) {
        const auto& modifier = m.second;
        if (!modifier || modifier->GetDefinition()->GetId() != id) continue;
        const auto& o = modifier->GetOwner();
        if (o && o->Equals(*owner)) ++count;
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
    if (!owner || !definition)
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
    if (definition->GetOwnerStackLimit() &&
        GetModifierOwnedByCount(definition->GetId(), owner) >= definition->GetOwnerStackLimit())
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::StackLimitReached);

    const auto& factory = m_ModifierLibrary.GetModifierFactoryByType(definition->GetTypeId());
    if (!factory) {
        GameEffects::Logging::FailedToAttachModifier(
            definition, owner->ToString(), "Cannot find modifier type in DynamicModifiers.");
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnsupportedType);
    }
    factory->ExtendArguments(definition);
    auto modifier = factory->Create(owner, definition);
    if (!modifier) {
        GameEffects::ValidateDefinitionResult valid = factory->ValidateDefinition(definition);
        if (valid == GameEffects::ValidateDefinitionResult::InvalidArguments) {
            GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Arguments");
        } else {
            GameEffects::Logging::FailedToAttachModifier(definition, owner->ToString(), "Invalid Definition");
            return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::UnknownError);
        }
        return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::InvalidArguments);
    }

    modifier->SetInstanceId(instanceId);
    m_Modifiers.emplace(modifier->GetInstanceId(), modifier);
    GameEffects::Logging::AttachingModifier(modifier->ToString(), modifier->GetDefinition(), owner->ToString());
    modifier->LoadState(std::move(subjects), std::move(trackedObjects),
                        std::move(ignoredObjects), bActivate, bWasActivated);
    return GameEffects::AttachModifierResult(GameEffects::AttachModifierResultCode::Success, modifier);
}

// Linux XP2 RVA 0x232ffd0
FAutoArchive* GameEffects::ModifierSystem::CreateDynamicModifier(
    FAutoArchiveHeader&, Serialization::IStream& archiveData) {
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
        char szTmp[0x117];
        uint uiLen = Platform::vscprintf_dargs(
            "CreateDynamicModifier failed to create modifier! ErrorCode: %i\r\n",
            static_cast<int>(result.Code));
        uint64 globalTimestampEnable = 1;
        uint64 globalDisplayAssertEnable = 1;
        Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
        if (globalTimestampEnable) {
            Platform::DateTime time;
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
            const uint uiMaxBufferSize = 0x17;
            const uint uiTimestampLength = Platform::snprintf(
                szTmp, uiMaxBufferSize, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
            uiLen += uiTimestampLength;
            if (uiLen >= 0x118) {
                const uint uiTotalLength = uiLen + 1;
                const uint uiFullLength = uiLen;
                const char* const file = "../../Public/Mac/GameCore/AutoGen/../../../../../Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.cpp";
                char* szHeapTmp = static_cast<char*>(Platform::Malloc(uiTotalLength, file, 0x13f, 3, 0));
                char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(uiTotalLength, file, 0x13f, 3, 0));
                Platform::memset(szHeapTmp, 0, uiTotalLength);
                Platform::memset(szHeapTmp2, 0, uiTotalLength);
                Platform::snprintf(szHeapTmp, uiFullLength,
                    "CreateDynamicModifier failed to create modifier! ErrorCode: %i\r\n",
                    static_cast<int>(result.Code));
                Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
                Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
                Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiLen);
                Platform::Free(szHeapTmp);
                Platform::Free(szHeapTmp2);
            } else {
                char szTmp2[0x100];
                Platform::snprintf(szTmp2, sizeof(szTmp2),
                    "CreateDynamicModifier failed to create modifier! ErrorCode: %i\r\n",
                    static_cast<int>(result.Code));
                Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
            }
        } else {
            uiLen = Platform::snprintf(szTmp, 0x117,
                "CreateDynamicModifier failed to create modifier! ErrorCode: %i\r\n",
                static_cast<int>(result.Code));
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
        }
        return nullptr;
    }
    return &result.Modifier->GetAutoArchive();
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
        char szTmp[0x117];
        uint uiLen = Platform::vscprintf_dargs(
            "DynamicModifierDesynced failed to find desynced modifier (%i)\r\n",
            modifierID.GetID());
        uint64 globalTimestampEnable = 1;
        uint64 globalDisplayAssertEnable = 1;
        Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
        if (globalTimestampEnable) {
            Platform::DateTime time;
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
            const uint uiMaxBufferSize = 0x17;
            const uint uiTimestampLength = Platform::snprintf(
                szTmp, uiMaxBufferSize, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
            uiLen += uiTimestampLength;
            if (uiLen >= 0x118) {
                const uint uiTotalLength = uiLen + 1;
                const uint uiFullLength = uiLen;
                const char* const file = "../../Public/Mac/GameCore/AutoGen/../../../../../Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.cpp";
                char* szHeapTmp = static_cast<char*>(Platform::Malloc(uiTotalLength, file, 0x15a, 3, 0));
                char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(uiTotalLength, file, 0x15a, 3, 0));
                Platform::memset(szHeapTmp, 0, uiTotalLength);
                Platform::memset(szHeapTmp2, 0, uiTotalLength);
                Platform::snprintf(szHeapTmp, uiFullLength,
                    "DynamicModifierDesynced failed to find desynced modifier (%i)\r\n",
                    modifierID.GetID());
                Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
                Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
                Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiLen);
                Platform::Free(szHeapTmp);
                Platform::Free(szHeapTmp2);
            } else {
                char szTmp2[0x100];
                Platform::snprintf(szTmp2, sizeof(szTmp2),
                    "DynamicModifierDesynced failed to find desynced modifier (%i)\r\n",
                    modifierID.GetID());
                Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
            }
        } else {
            uiLen = Platform::snprintf(szTmp, 0x117,
                "DynamicModifierDesynced failed to find desynced modifier (%i)\r\n",
                modifierID.GetID());
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
        }
        return;
    } else {
    GameEffects::ModifierObjectReference owner = modifierRef->GetOwner();
    GameEffects::ModifierDefinitionReference definition = modifierRef->GetDefinition();
    GameEffects::ModifierObjectReferenceList subjects = modifierRef->GetSubjects();
    GameEffects::ModifierObjectReferenceList trackedObjects = modifierRef->GetTrackedObjects();
    GameEffects::ModifierObjectReferenceList ignoredObjects = modifierRef->GetIgnoredObjects();
    bool activated = modifierRef->IsActivated();
    bool wasActivated = modifierRef->WasActivated();
    modifierRef->Disable();
    GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().ClearModifier(modifierRef);
    modifierRef.reset();
    GameEffects::AttachModifierResult result =
        GameCore::Context::Globals::GetGame()->GetGameEffects()->GetModifierSystem().AttachModifierWithState(
            owner, std::move(definition), std::move(subjects), std::move(trackedObjects),
            std::move(ignoredObjects), activated, wasActivated, modifierID.GetID());
    if (result.Code != GameEffects::AttachModifierResultCode::Success) {
        char szTmp[0x117];
        uint uiLen = Platform::vscprintf_dargs(
            "DynamicModifierDesynced failed to create modifier!\r\n");
        uint64 globalTimestampEnable = 1;
        uint64 globalDisplayAssertEnable = 1;
        Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
        if (globalTimestampEnable) {
            Platform::DateTime time;
            Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
            const uint uiMaxBufferSize = 0x17;
            const uint uiTimestampLength = Platform::snprintf(
                szTmp, uiMaxBufferSize, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
            uiLen += uiTimestampLength;
            if (uiLen >= 0x118) {
                const uint uiTotalLength = uiLen + 1;
                const uint uiFullLength = uiLen;
                const char* const file = "../../Public/Mac/GameCore/AutoGen/../../../../../Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.cpp";
                char* szHeapTmp = static_cast<char*>(Platform::Malloc(uiTotalLength, file, 0x16f, 3, 0));
                char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(uiTotalLength, file, 0x16f, 3, 0));
                Platform::memset(szHeapTmp, 0, uiTotalLength);
                Platform::memset(szHeapTmp2, 0, uiTotalLength);
                Platform::snprintf(szHeapTmp, uiFullLength,
                    "DynamicModifierDesynced failed to create modifier!\r\n");
                Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
                Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
                Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiLen);
                Platform::Free(szHeapTmp);
                Platform::Free(szHeapTmp2);
            } else {
                char szTmp2[0x100];
                Platform::snprintf(szTmp2, sizeof(szTmp2),
                    "DynamicModifierDesynced failed to create modifier!\r\n");
                Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
                Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
            }
        } else {
            uiLen = Platform::snprintf(szTmp, 0x117,
                "DynamicModifierDesynced failed to create modifier!\r\n");
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiLen);
        }
    }
    }
}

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
    if (it == m_Modifiers.end()) return false;
    GameEffects::ModifierReference modifier = it->second;
    m_Modifiers.erase(it);
    modifier.reset();
    return true;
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
