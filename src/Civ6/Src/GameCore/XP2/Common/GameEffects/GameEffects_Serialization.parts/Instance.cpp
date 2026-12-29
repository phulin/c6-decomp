#include "Civ6/Src/GameCore/Shared/Stopwatch.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ModifierSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "au/Serialization/GameEffects/Instance.cpp.h"

#include <cstdint>
#include <string>
#include <tuple>
#include <utility>

static unsigned char Instance_CurrentVersion = 4;

namespace Serialization {

// Linux XP2 RVA 0x23f4b20
OStream& operator<<(OStream& saveTo, const GameEffects::Instance& readFrom) {
    const std::string guard = "GAME_EFFECTS";
    saveTo << guard;
    saveTo << Instance_CurrentVersion;

    GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
    pool->Trim();
    auto& weak = pool->GetObjects();
    GameEffects::ModifierObjectReferenceList objects;
    objects.reserve(weak.size());
    for (auto& o : weak) {
        auto& w = std::get<1>(o);
        auto sp = w.lock();
        if (sp && !sp->IsTemporary()) {
            objects.push_back(std::move(sp));
        }
    }

    saveTo << static_cast<unsigned int>(objects.size());
    for (auto& o : objects) {
        saveTo << o->GetInstanceId();
        saveTo << o;
    }

    saveTo << readFrom.GetRequirementSystem();
    saveTo << readFrom.GetModifierSystem();
    saveTo << guard;
    return saveTo;
}

// Linux XP2 RVA 0x23f5e70
IStream& operator>>(IStream& loadFrom, GameEffects::Instance& instance) {
    GameCore::Stopwatch kStopwatch("Game Effects Deserialization", 0, nullptr, 0, false, true);
    const std::string guard = "GAME_EFFECTS";
    std::string startGuardValue;
    loadFrom >> startGuardValue;

    unsigned char version = 0;
    loadFrom >> version;

    GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
    GameEffects::ModifierObjectReferenceList temporaryObjects;
    if (version >= 4) {
        GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
        pool->Trim();
        uint32_t count = 0;
        loadFrom >> count;
        temporaryObjects.reserve(count);
        for (uint32_t i = 0; i < count; ++i) {
            int instanceId = 0;
            loadFrom >> instanceId;
            pool->SetNextInstanceId(instanceId);

            GameEffects::ModifierObjectReference o;
            loadFrom >> o;
            if (o) {
                temporaryObjects.push_back(std::move(o));
            }
        }
    }

    if (version <= 2) {
        GameEffects::ModifierSystem& modifierSystem = instance.GetModifierSystem();
        loadFrom >> modifierSystem;
        if (version >= 2) {
            GameEffects::RequirementSystem& requirementSystem = instance.GetRequirementSystem();
            loadFrom >> requirementSystem;
        }
    } else {
        GameEffects::RequirementSystem& requirementSystem = instance.GetRequirementSystem();
        loadFrom >> requirementSystem;
        GameEffects::ModifierSystem& modifierSystem = instance.GetModifierSystem();
        loadFrom >> modifierSystem;
        requirementSystem.ReleaseTemporaryRequirements();
    }
    temporaryObjects.clear();

    pool->Trim();
    std::string endGuardValue;
    loadFrom >> endGuardValue;
    return loadFrom;
}

} // namespace Serialization
