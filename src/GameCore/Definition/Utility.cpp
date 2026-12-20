#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"

namespace GameCore::Definition {
using GameCore::Utilities::MakeHash;

// Linux XP2 RVA 0x21f10f0
Utility::Id Utility::NameToBeliefClassType(Hash name) {
    switch (name) {
    case 0x7fa7256eu: return 0;
    case 0xe48fe0b5u: return 1;
    case 0x2bff8a3fu: return 2;
    case 0xb1a49953u: return 3;
    case 0x0ce5068cu: return 4;
    default: return -1;
    }
}

// Linux XP2 RVA 0x21f1150
BeliefYieldTypes Utility::NameToBeliefYieldType(int name) {
    switch (static_cast<Hash>(name)) {
    case 0x2e0206b3u: return BeliefYieldTypes(0);
    case 0x2bf0aa17u: return BeliefYieldTypes(1);
    case 0x3d8939cau: return BeliefYieldTypes(2);
    case 0x4e39e7f2u: return BeliefYieldTypes(3);
    case 0xa3e7f7d6u: return BeliefYieldTypes(4);
    case 0x1786cfcau: return BeliefYieldTypes(5);
    default: return BeliefYieldTypes(-1);
    }
}

// Linux XP2 RVA 0x21f1230
Utility::Id Utility::NameToCostProgressionModel(Hash name) {
    switch (name) {
    case 0x33b005a1u: return 0;
    case 0x12897359u: return 1;
    case 0xc3359851u: return 2;
    case 0x20325b0cu: return 3;
    case 0xe3b02906u: return 4;
    case 0xf594ad38u: return 5;
    case 0xe8a4b88du: return 6;
    case 0x582cdfd9u: return 7;
    case 0xb0746159u: return 8;
    default: return -1;
    }
}

// Linux XP2 RVA 0x21f1620
FreePowerSourceTypes Utility::NameToFreePowerSourceType(int name) {
    switch (static_cast<Hash>(name)) {
    case 0x408bfea3u: return FreePowerSourceTypes(0); // Geothermal
    case 0x910c2a9fu: return FreePowerSourceTypes(1); // Solar
    case 0xf20acca0u: return FreePowerSourceTypes(2); // Water
    case 0xa1f575f4u: return FreePowerSourceTypes(3); // Wind
    case 0xff593bb0u: return FreePowerSourceTypes(4); // Misc
    default: return FreePowerSourceTypes(-1);
    }
}

// Linux XP2 RVA 0x21f16d0
Utility::Id Utility::NameToDirectionType(Hash name) {
    switch (name) {
    case 0xd5c38cb8u: return 0;
    case 0x4aa783a4u: return 1;
    case 0x4deb1710u: return 2;
    case 0xb0f220d8u: return 3;
    case 0xb7beb46cu: return 4;
    case 0x28dabb70u: return 5;
    default: return -1;
    }
}

// Linux XP2 RVA 0x21f13e0
Utility::Id Utility::NameToGreatWorkSlotType(Hash name, const SlotIds& ids) {
    switch (name) {
    case 0x6868a539u: return ids.artifact;
    case 0x6db6854cu: return ids.cathedral;
    case 0x699389cbu: return ids.art;
    case 0x8abfc848u: return ids.relic;
    case 0xc8609506u: return ids.palace;
    case 0x2f6c7bc9u: return ids.music;
    case 0x3e60d2deu: return ids.product;
    case 0xd8878949u: return ids.hero;
    case 0x00b22be8u: return ids.writing;
    default: return -1;
    }
}

// Linux XP2 RVA 0x21f14a0
Utility::Id Utility::NameToGreatWorkObjectType(Hash name, const ObjectIds& ids) {
    switch (name) {
    case 0xb487a51fu: return ids.music;
    case 0xb6bb2d49u: return ids.writing;
    case 0xc90f3f41u: return ids.artifact;
    case 0x14aa6b96u: return ids.portrait;
    case 0x1e0e0bf4u: return ids.landscape;
    case 0x579bef89u: return ids.hero;
    case 0x8869d47fu: return ids.product;
    case 0xaca72322u: return ids.religious;
    case 0x05afb7a8u: return ids.sculpture;
    case 0x1154169eu: return ids.relic;
    default: return -1;
    }
}

// Linux XP2 RVA 0x21f1730
const char* Utility::GreatPersonActionAttachmentTargetTypeToName(Id target) {
    static constexpr const char* names[] = {
        "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_PLAYER",
        "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_IN_TILE",
        "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_WONDER_IN_TILE",
        "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_GREATPERSON",
        "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_DOMAIN_MILITARY_IN_TILE",
        "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_CITY",
    };
    return static_cast<Hash>(target) < 6 ? names[target] : "NO_GREAT_PERSON_ACTION_ATTACHMENT_TARGET";
}

// Linux XP2 RVA 0x21f1750
bool Utility::IsResourceBonus(Id resource, const GameCore::AI::ValueManager& definitions) {
    static const auto expected = MakeHash("RESOURCECLASS_BONUS");
    return resource != -1 &&
           MakeHash(definitions.resources.at(resource).GetResourceClassType()) == expected;
}

bool Utility::IsResourceLuxury(const Resource& resource) {
    static const auto expected = MakeHash("RESOURCECLASS_LUXURY");
    return MakeHash(resource.GetResourceClassType()) == expected;
}

// Linux XP2 RVA 0x21f17f0
bool Utility::IsResourceLuxury(ResourceTypes resource) {
    return resource != ResourceTypes{-1} &&
           IsResourceLuxury(*Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource)));
}

bool Utility::IsResourceStrategic(const Resource& resource) {
    static const auto expected = MakeHash("RESOURCECLASS_STRATEGIC");
    return MakeHash(resource.GetResourceClassType()) == expected;
}

// Linux XP2 RVA 0x21f1880
bool Utility::IsResourceStrategic(ResourceTypes resource) {
    return resource != ResourceTypes{-1} &&
           IsResourceStrategic(*Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource)));
}

// Linux XP2 RVA 0x21f1910
bool Utility::IsResourceArtifact(Id resource, const GameCore::AI::ValueManager& definitions) {
    static const auto expected = MakeHash("RESOURCECLASS_ARTIFACT");
    return resource != -1 &&
           MakeHash(definitions.resources.at(resource).GetResourceClassType()) == expected;
}

// Linux XP2 RVA 0x21f19a0
bool Utility::IsResourceLeyline(Id resource, const GameCore::AI::ValueManager& definitions) {
    static const auto expected = MakeHash("RESOURCECLASS_LEY_LINE");
    return resource != -1 &&
           MakeHash(definitions.resources.at(resource).GetResourceClassType()) == expected;
}

}  // namespace GameCore::Definition
