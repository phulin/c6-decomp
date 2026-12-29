#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameEffects/ModifierDefinitionReference.cpp.h"

#include <utility>
#include <vector>

static unsigned char ModifierDefinition_CurrentVersion = 3;

namespace Serialization {

template<class T, class Allocator>
OStream& operator<<(OStream&, const std::vector<T, Allocator>&);

template<class T, class Allocator>
IStream& operator>>(IStream&, std::vector<T, Allocator>&);

// Linux XP2 RVA 0x23f7fe0
OStream& operator<<(OStream& saveTo, const GameEffects::ModifierDefinitionReference& definition) {
    const auto id = definition->GetId();
    const auto typeId = definition->GetTypeId();
    const bool permanent = definition->IsPermanent();
    const bool runOnce = definition->IsRunOnce();
    const bool newOnly = definition->IsNewOnly();
    const bool repeatable = definition->IsRepeatable();
    const auto ownerRequirementSetId = definition->GetOwnerRequirementSetId();
    const auto subjectRequirementSetId = definition->GetSubjectRequirementSetId();
    const auto arguments = definition->GetArguments();
    const auto ownerStackLimit = definition->GetOwnerStackLimit();
    const auto subjectStackLimit = definition->GetSubjectStackLimit();

    saveTo << ModifierDefinition_CurrentVersion;
    saveTo << id;
    saveTo << typeId;
    saveTo << permanent;
    saveTo << runOnce;
    saveTo << ownerRequirementSetId;
    saveTo << subjectRequirementSetId;
    saveTo << arguments;
    saveTo << newOnly;
    saveTo << ownerStackLimit;
    saveTo << subjectStackLimit;
    saveTo << repeatable;
    return saveTo;
}

// Linux XP2 RVA 0x23f81d0
IStream& operator>>(IStream& loadFrom, GameEffects::ModifierDefinitionReference& definition) {
    unsigned char version = 0;
    loadFrom >> version;

    GameEffects::ModifierId id;
    loadFrom >> id;

    GameEffects::ModifierTypeId typeId;
    loadFrom >> typeId;

    bool permanent = false;
    loadFrom >> permanent;

    bool runOnce = false;
    loadFrom >> runOnce;

    GameEffects::RequirementSetId ownerRequirementSetId;
    loadFrom >> ownerRequirementSetId;

    GameEffects::RequirementSetId subjectRequirementSetId;
    loadFrom >> subjectRequirementSetId;

    GameEffects::ArgumentList arguments;
    loadFrom >> arguments;

    bool newOnly = false;
    bool repeatable = false;
    unsigned short subjectStackLimit = 0;
    unsigned short ownerStackLimit = 0;
    if (version >= 2) {
        loadFrom >> newOnly;
        loadFrom >> ownerStackLimit;
        loadFrom >> subjectStackLimit;
        if (version >= 3) {
            loadFrom >> repeatable;
        }
    }

    GameEffects::ModifierFlags flags;
    flags.Permanent = permanent;
    flags.RunOnce = runOnce;
    flags.NewOnly = newOnly;
    flags.Repeatable = repeatable;
    definition.reset(new GameEffects::SimpleModifierDefinition(
        std::move(id), typeId, flags, std::move(arguments),
        std::move(ownerRequirementSetId), std::move(subjectRequirementSetId),
        ownerStackLimit, subjectStackLimit));
    return loadFrom;
}

} // namespace Serialization
