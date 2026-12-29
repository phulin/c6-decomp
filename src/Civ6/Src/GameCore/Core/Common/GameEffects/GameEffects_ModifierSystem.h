#pragma once

#include "Reconstruction/inc/Libraries.hpp"
#include "Reconstruction/inc/MSVC2012.hpp"

class FAutoArchive;
class FAutoArchiveHeader;
class FAutoVariableBase;
namespace GameEffects { struct AttachModifierResult; }
namespace GameEffects { class IModifier; }
namespace GameEffects { class IModifierDefinition; }
namespace GameEffects { class Instance; }
namespace Serialization { class IStream; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierLibrary.h"

namespace GameEffects {

class ModifierSystem {
    GameEffects::Instance & m_GameEffects;
    GameEffects::ModifierLibrary m_ModifierLibrary;
    GameEffects::CollectionTypeId m_CollectionOwnerTypeId;
    std::map<int, std::shared_ptr<GameEffects::IModifier>, std::less<int>, std::allocator<std::pair<const int, std::shared_ptr<GameEffects::IModifier> > > > m_Modifiers;
    std::MSVC2012::unordered_map<std::basic_string<char>, std::shared_ptr<GameEffects::IModifierDefinition>, std::MSVC2012::hash<std::basic_string<char> >, std::equal_to<std::basic_string<char> >, std::allocator<std::pair<const std::basic_string<char>, std::shared_ptr<GameEffects::IModifierDefinition> > > > m_ModifierDefinitions;
    int m_nextModifierId;
public:
    // XP2 declaration 0x232efd0
    ModifierSystem(GameEffects::Instance & gameEffects);
    // XP2 declaration 0x232f040
    ~ModifierSystem() = default;
    ModifierSystem(const GameEffects::ModifierSystem &);
    ModifierSystem(GameEffects::ModifierSystem &&);
    // XP2 declaration 0x2328cf0
    void Initialize();
    // XP2 declaration 0x232f070
    int GetNextModifierId() const;
    // XP2 declaration 0x232f080
    void SetNextModifierId(int value);
    // XP2 declaration 0x232f090
    GameEffects::ModifierLibrary & GetLibrary();
    // XP2 declaration 0x232f0a0
    void AddModifierDefinition(GameEffects::ModifierDefinitionReference definition);
    // XP2 declaration 0x23289b0
    void ClearAllModifierDefinitions();
    // XP2 declaration 0x232f120
    GameEffects::ModifierDefinitionReferenceList GetModifierDefinitions() const;
    // XP2 declaration 0x232f1e0
    GameEffects::ModifierDefinitionReference GetModifierDefinition(const GameEffects::ModifierId & id) const;
    // XP2 declaration 0x232f250
    bool GetDynamicModifierDetails(GameEffects::ModifierTypeId modifierTypeId, GameEffects::CollectionTypeId & collectionTypeId, GameEffects::EffectTypeId & effectTypeId) const;
    // XP2 declaration 0x232f2d0
    GameEffects::AttachModifierResult AttachModifier(const GameEffects::ModifierObjectReference & owner, const GameEffects::ModifierId & id, bool bActivate);
    // XP2 declaration 0x232f720
    GameEffects::AttachModifierResult AttachModifier(const GameEffects::ModifierObjectReference & owner, const GameEffects::ModifierId & id, GameEffects::ArgumentList extraArguments, bool bActivate);
    // XP2 declaration 0x232f380
    GameEffects::AttachModifierResult AttachModifier(const GameEffects::ModifierObjectReference & owner, const GameEffects::ModifierDefinitionReference & definition, bool activate);
    // XP2 declaration 0x232f810
    GameEffects::AttachModifierResult AttachModifier(const GameEffects::ModifierObjectReference & owner, const GameEffects::ModifierDefinitionReference & definition, GameEffects::ArgumentList extraArguments, bool bActivate);
    // XP2 declaration 0x232fa90
    GameEffects::AttachModifierResult AttachModifierWithState(const GameEffects::ModifierObjectReference & owner, GameEffects::ModifierDefinitionReference definition, GameEffects::ModifierObjectReferenceList subjects, GameEffects::ModifierObjectReferenceList trackedObjects, GameEffects::ModifierObjectReferenceList ignoredObjects, bool bActivate, bool bWasActivated, int instanceId);
    // XP2 declaration 0x232ffd0
    static FAutoArchive * CreateDynamicModifier(FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData);
    // XP2 declaration 0x23306a0
    static bool DestroyDynamicModifier(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x23307d0
    static void DynamicModifierDesynced(FAutoVariableBase * desyncedVariable);
    // XP2 declaration 0x2328980
    void ClearAllModifiers();
    // XP2 declaration 0x2330fd0
    void ClearModifiers(const GameEffects::ModifierObjectReference & owner);
    // XP2 declaration 0x23307b0
    void ClearModifier(const GameEffects::ModifierReference & modifier);
    // XP2 declaration 0x2331050
    bool ClearModifier(int modifierID);
    // XP2 declaration 0x23286b0
    void DisableAllModifiers();
    // XP2 declaration 0x2331100
    GameEffects::ModifierReferenceList GetAllModifiers() const;
    // XP2 declaration 0x2331200
    GameEffects::ModifierReferenceList GetModifiersAffecting(const GameEffects::ModifierObjectReference & subject) const;
    // XP2 declaration 0x2331310
    GameEffects::ModifierReferenceList GetModifiersOwnedBy(const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x2331400
    GameEffects::ModifierReferenceList GetModifiersReferencing(const GameEffects::ModifierObjectReference & object) const;
    // XP2 declaration 0x2330750
    GameEffects::ModifierReference GetModifier(int modifierID) const;
    // XP2 declaration 0x232f920
    int GetModifierOwnedByCount(const GameEffects::ModifierId & id, const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x2331500
    int GetModifierAffectedByCount(const GameEffects::ModifierId & id, const GameEffects::ModifierObjectReference & subject) const;
    // XP2 declaration 0x2331560
    void ObjectDestroyed(GameEffects::ModifierObjectReference & object);
};

enum class AttachModifierResultCode : int { Success = 0, UnsupportedType = 1, InvalidArguments = 2, UnknownError = 3, StackLimitReached = 4, };

struct AttachModifierResult {
    GameEffects::AttachModifierResultCode Code;
    GameEffects::ModifierReference Modifier;
    // XP2 declaration 0x2331590
    AttachModifierResult(GameEffects::AttachModifierResultCode code);
    // XP2 declaration 0x23315a0
    AttachModifierResult(GameEffects::AttachModifierResultCode code, GameEffects::ModifierReference reference);
};

} // namespace GameEffects

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
inline int GameEffects::ModifierSystem::GetNextModifierId() const { return m_nextModifierId; }
inline void GameEffects::ModifierSystem::SetNextModifierId(int value) { this->m_nextModifierId = value; }
inline GameEffects::ModifierLibrary & GameEffects::ModifierSystem::GetLibrary() { return m_ModifierLibrary; }
inline void GameEffects::ModifierSystem::ClearAllModifierDefinitions() {
    m_ModifierDefinitions.clear();
}
inline void GameEffects::ModifierSystem::Initialize() {
    m_ModifierLibrary.Initialize();
    m_CollectionOwnerTypeId = GameCore::Utilities::MakeHash("COLLECTION_OWNER");
}
