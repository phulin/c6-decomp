#include "Reconstruction/src/MSVC2012.inl"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameEffects/ModifierSystem.cpp.h"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <iterator>
#include <utility>
#include <vector>

static unsigned char ModifierSystem_CurrentVersion = 5;

namespace Serialization {

template<class T, class Allocator>
OStream& operator<<(OStream&, const std::vector<T, Allocator>&);
template<class T, class Allocator>
IStream& operator>>(IStream&, std::vector<T, Allocator>&);

// Linux XP2 RVA 0x23f5750
OStream& operator<<(OStream& saveTo, const GameEffects::ModifierSystem& modifierSystem) {
    saveTo << ModifierSystem_CurrentVersion;

    saveTo << modifierSystem.GetNextModifierId();

    std::vector<std::shared_ptr<GameEffects::IModifier>,
                GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifier>>> modifiers =
        modifierSystem.GetAllModifiers();
    std::vector<GameEffects::ModifierDefinitionReference> persist_definitions;
    {
        std::MSVC2012::unordered_set<GameEffects::IModifierDefinition*,
                                     std::MSVC2012::hash<GameEffects::IModifierDefinition*>,
                                     std::equal_to<GameEffects::IModifierDefinition*>,
                                     std::allocator<GameEffects::IModifierDefinition*>> definitions;
        persist_definitions.reserve(modifiers.size());
        for (const auto& modifier : modifiers) {
            const auto& definition = modifier->GetDefinition();
            const auto it = definitions.find(definition.get());
            if (it == definitions.end()) {
                definitions.emplace(definition.get());
                persist_definitions.emplace_back(definition);
            }
        }
    }

    saveTo << static_cast<uint32_t>(persist_definitions.size());
    for (const auto& definition : persist_definitions) saveTo << definition;

    saveTo << static_cast<uint32_t>(modifiers.size());

    for (auto& modifier : modifiers) {
        const auto& owner = modifier->GetOwner();
        const auto& definition = modifier->GetDefinition();
        const auto subjects = modifier->GetSubjects();
        const auto ignoredObjects = modifier->GetIgnoredObjects();
        const auto trackedObjects = modifier->GetTrackedObjects();
        const auto it = std::find(persist_definitions.begin(), persist_definitions.end(), definition);
        uint32_t definitionIndex = static_cast<uint32_t>(std::distance(persist_definitions.begin(), it));

        std::vector<int> persistSubjects;
        persistSubjects.reserve(subjects.size());
        std::vector<int> persistTrackedObjects;
        persistTrackedObjects.reserve(trackedObjects.size());
        std::vector<int> persistIgnoredObjects;
        persistIgnoredObjects.reserve(ignoredObjects.size());

        auto getInstanceId = [](const GameEffects::ModifierObjectReference& object) {
            if (!object || object->IsTemporary()) return 0;
            return object->GetInstanceId();
        };
        std::transform(subjects.begin(), subjects.end(), std::back_inserter(persistSubjects), getInstanceId);
        std::transform(trackedObjects.begin(), trackedObjects.end(),
                       std::back_inserter(persistTrackedObjects), getInstanceId);
        std::transform(ignoredObjects.begin(), ignoredObjects.end(),
                       std::back_inserter(persistIgnoredObjects), getInstanceId);

        ASL::StdLib::Sort::sort(persistSubjects.begin(), persistSubjects.end());
        ASL::StdLib::Sort::sort(persistTrackedObjects.begin(), persistTrackedObjects.end());
        ASL::StdLib::Sort::sort(persistIgnoredObjects.begin(), persistIgnoredObjects.end());
        persistSubjects.erase(std::remove(persistSubjects.begin(), persistSubjects.end(), 0),
                              persistSubjects.end());
        persistTrackedObjects.erase(std::remove(persistTrackedObjects.begin(), persistTrackedObjects.end(), 0),
                                    persistTrackedObjects.end());
        persistIgnoredObjects.erase(std::remove(persistIgnoredObjects.begin(), persistIgnoredObjects.end(), 0),
                                    persistIgnoredObjects.end());

        saveTo << owner->GetInstanceId();
        saveTo << definitionIndex;
        Serialization::operator<<(saveTo, persistSubjects);
        saveTo << modifier->IsActivated();
        saveTo << modifier->WasActivated();
        saveTo << modifier->GetInstanceId();
        Serialization::operator<<(saveTo, persistTrackedObjects);
        Serialization::operator<<(saveTo, persistIgnoredObjects);
    }

    return saveTo;
}

// Linux XP2 RVA 0x23f7030
IStream& operator>>(IStream& loadFrom, GameEffects::ModifierSystem& modifierSystem) {
    unsigned char version = 0;
    loadFrom >> version;

    if (version >= 3) {
        int nextModifierId = 0;
        loadFrom >> nextModifierId;
        modifierSystem.SetNextModifierId(nextModifierId);
    } else {
        modifierSystem.SetNextModifierId(0);
    }

    std::vector<GameEffects::ModifierDefinitionReference> definitions;
    if (version >= 5) {
        uint32_t count;
        loadFrom >> count;
        definitions.reserve(count);
        for (uint32_t i = 0; i < count; ++i) {
            GameEffects::ModifierDefinitionReference definition;
            loadFrom >> definition;
            definitions.emplace_back(std::move(definition));
        }
    }

    if (version >= 5) {
        GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();

        uint32_t modifierCount = 0;
        loadFrom >> modifierCount;
        for (uint32_t i = 0; i < modifierCount; ++i) {
            int ownerId = 0;
            GameEffects::ModifierObjectReference owner;
            GameEffects::ModifierDefinitionReference definition;
            std::vector<int> subjectIds;
            GameEffects::ModifierObjectReferenceList subjects;
            std::vector<int> trackedObjectIds;
            GameEffects::ModifierObjectReferenceList trackedObjects;
            std::vector<int> ignoredObjectIds;
            GameEffects::ModifierObjectReferenceList ignoredObjects;
            bool bActivated = false;
            bool bWasActivated = false;

            loadFrom >> ownerId;
            uint32_t index = 0;
            loadFrom >> index;
            definition = definitions[index];

            Serialization::operator>>(loadFrom, subjectIds);
            loadFrom >> bActivated;
            loadFrom >> bWasActivated;
            int instanceId = 0;
            loadFrom >> instanceId;
            Serialization::operator>>(loadFrom, trackedObjectIds);
            Serialization::operator>>(loadFrom, ignoredObjectIds);

            auto getObjectById = [&pool](int id) { return pool->FindObject(id); };
            owner = getObjectById(ownerId);
            subjects.reserve(subjectIds.size());
            std::transform(subjectIds.begin(), subjectIds.end(), std::back_inserter(subjects), getObjectById);
            trackedObjects.reserve(trackedObjectIds.size());
            std::transform(trackedObjectIds.begin(), trackedObjectIds.end(), std::back_inserter(trackedObjects), getObjectById);
            ignoredObjects.reserve(ignoredObjectIds.size());
            std::transform(ignoredObjectIds.begin(), ignoredObjectIds.end(), std::back_inserter(ignoredObjects), getObjectById);

            auto result = modifierSystem.AttachModifierWithState(
                owner, std::move(definition), std::move(subjects), std::move(trackedObjects),
                std::move(ignoredObjects), bActivated, bWasActivated, instanceId);
        }
    } else {
        uint32_t count = 0;
        loadFrom >> count;
        for (uint32_t i = 0; i < count; ++i) {
            GameEffects::ModifierObjectReference owner;
            GameEffects::ModifierDefinitionReference definition;
            GameEffects::ModifierObjectReferenceList subjects;
            GameEffects::ModifierObjectReferenceList trackedObjects;
            GameEffects::ModifierObjectReferenceList ignoredObjects;
            bool bActivated = false;
            bool bWasActivated = false;

            loadFrom >> owner;
            loadFrom >> definition;
            loadFrom >> subjects;
            loadFrom >> bActivated;
            if (version > 0) loadFrom >> bWasActivated;
            int instanceId = 0;
            if (version >= 3) {
                loadFrom >> instanceId;
            } else {
                instanceId = modifierSystem.GetNextModifierId();
                modifierSystem.SetNextModifierId(instanceId + 1);
            }
            if (version >= 4) {
                loadFrom >> trackedObjects;
                loadFrom >> ignoredObjects;
            }

            auto result = modifierSystem.AttachModifierWithState(
                owner, std::move(definition), std::move(subjects), std::move(trackedObjects),
                std::move(ignoredObjects), bActivated, bWasActivated, instanceId);
        }
    }

    return loadFrom;
}

} // namespace Serialization
