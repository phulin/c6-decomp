#pragma once

#include <cstdint>

namespace c6::plot_yield { struct Definitions; }

namespace GameCore::Definition {
struct Utility {
    using Id = std::int32_t;
    using Hash = std::uint32_t;

    static Id NameToBeliefClassType(Hash name);
    static Id NameToCostProgressionModel(Hash name);
    static Id NameToDirectionType(Hash name);

    struct SlotIds {
        Id artifact = -1;
        Id cathedral = -1;
        Id art = -1;
        Id relic = -1;
        Id palace = -1;
        Id music = -1;
        Id product = -1;
        Id hero = -1;
        Id writing = -1;
    };
    static Id NameToGreatWorkSlotType(Hash name, const SlotIds& ids);

    struct ObjectIds {
        Id music = -1;
        Id writing = -1;
        Id artifact = -1;
        Id portrait = -1;
        Id landscape = -1;
        Id hero = -1;
        Id product = -1;
        Id religious = -1;
        Id sculpture = -1;
        Id relic = -1;
    };
    static Id NameToGreatWorkObjectType(Hash name, const ObjectIds& ids);

    static const char* GreatPersonActionAttachmentTargetTypeToName(Id target);
    static bool IsResourceBonus(Id resource, const c6::plot_yield::Definitions& definitions);
    static bool IsResourceArtifact(Id resource, const c6::plot_yield::Definitions& definitions);
    static bool IsResourceLeyline(Id resource, const c6::plot_yield::Definitions& definitions);
};
}  // namespace GameCore::Definition
