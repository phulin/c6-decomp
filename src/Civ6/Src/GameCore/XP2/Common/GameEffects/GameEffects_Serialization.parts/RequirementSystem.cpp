#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ObjectPool.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "au/Serialization/GameEffects/RequirementSystem.cpp.h"

#include <cstdint>
#include <string>
#include <utility>

static unsigned char RequirementSystem_CurrentVersion = 3;

namespace Serialization {

// Linux XP2 RVA 0x23f54c0
OStream& operator<<(OStream& saveTo, const GameEffects::RequirementSystem& requirementSystem) {
    saveTo << RequirementSystem_CurrentVersion;
    auto reqs = requirementSystem.GetAllRequirements();
    uint32_t size = 0;
    for (auto& req : reqs) {
        if (req->IsEphemeral()) continue;
        const auto& definition = req->GetDefinition();
        if (!definition) continue;
        if (definition->GetId().empty()) continue;
        const auto& subject = req->GetSubject();
        const auto& context = req->GetContext();
        if (!subject) continue;
        if (subject->IsTemporary()) continue;
        if (context && context->IsTemporary()) continue;
        ++size;
    }
    saveTo << size;

    for (auto& req : reqs) {
        if (req->IsEphemeral()) continue;
        const auto& definition = req->GetDefinition();
        if (!definition) continue;
        if (definition->GetId().empty()) continue;
        const auto& subject = req->GetSubject();
        const auto& context = req->GetContext();
        if (!subject) continue;
        if (subject->IsTemporary()) continue;
        if (context && context->IsTemporary()) continue;

        saveTo << req->GetDefinition()->GetId();
        {
            int id = context ? context->GetInstanceId() : 0;
            saveTo << id;
        }
        {
            int id = subject->GetInstanceId();
            saveTo << id;
        }
        const unsigned char state = static_cast<unsigned char>(req->GetState());
        saveTo << state;
    }
    return saveTo;
}

// Linux XP2 RVA 0x23f7d20
IStream& operator>>(IStream& loadFrom, GameEffects::RequirementSystem& requirementSystem) {
    unsigned char version = 0;
    loadFrom >> version;
    if (version < 2) return loadFrom;

    uint32_t count = 0;
    loadFrom >> count;
    requirementSystem.ReserveTemporaryRequirements(count);
    if (count == 0) return loadFrom;

    uint32_t i = 0;
    do {
        {
            std::string requirementId;
            GameEffects::ModifierObjectReference context;
            GameEffects::ModifierObjectReference subject;
            unsigned char state = 1;
            loadFrom >> requirementId;

            if (version >= 3) {
                int contextId = 0;
                int subjectId = 0;
                loadFrom >> contextId;
                loadFrom >> subjectId;
                GameEffects::ObjectPool* pool = GameEffects::GetObjectPool();
                context = pool->FindObject(contextId);
                subject = pool->FindObject(subjectId);
            } else {
                loadFrom >> context;
                loadFrom >> subject;
            }

            loadFrom >> state;
            if (subject) {
                auto requirement = requirementSystem.GetRequirement(context, subject, requirementId);
                if (requirement && !requirement->IsEphemeral()) {
                    requirement->ForceState(static_cast<GameEffects::RequirementState>(state));
                    requirementSystem.AddTemporaryRequirement(std::move(requirement));
                }
            }
        }
        ++i;
    } while (i < count);
    return loadFrom;
}

} // namespace Serialization
