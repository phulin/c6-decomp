#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore {

// XP2 assigns these indices when loading the rules database.
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_PRODUCTION;
extern YieldTypes YIELD_GOLD;
extern YieldTypes YIELD_SCIENCE;
extern YieldTypes YIELD_CULTURE;
extern YieldTypes YIELD_FAITH;
extern GreatWorkSlotTypes GREATWORKSLOT_ART;
extern GreatWorkSlotTypes GREATWORKSLOT_ARTIFACT;
extern GreatWorkSlotTypes GREATWORKSLOT_CATHEDRAL;
extern GreatWorkSlotTypes GREATWORKSLOT_MUSIC;
extern GreatWorkSlotTypes GREATWORKSLOT_PALACE;
extern GreatWorkSlotTypes GREATWORKSLOT_RELIC;
extern GreatWorkSlotTypes GREATWORKSLOT_WRITING;
extern GreatWorkSlotTypes GREATWORKSLOT_HERO;
extern GreatWorkSlotTypes GREATWORKSLOT_PRODUCT;
extern GreatWorkObjectTypes GREATWORKOBJECT_SCULPTURE;
extern GreatWorkObjectTypes GREATWORKOBJECT_PORTRAIT;
extern GreatWorkObjectTypes GREATWORKOBJECT_LANDSCAPE;
extern GreatWorkObjectTypes GREATWORKOBJECT_RELIGIOUS;
extern GreatWorkObjectTypes GREATWORKOBJECT_ARTIFACT;
extern GreatWorkObjectTypes GREATWORKOBJECT_WRITING;
extern GreatWorkObjectTypes GREATWORKOBJECT_MUSIC;
extern GreatWorkObjectTypes GREATWORKOBJECT_RELIC;
extern GreatWorkObjectTypes GREATWORKOBJECT_HERO;
extern GreatWorkObjectTypes GREATWORKOBJECT_PRODUCT;

} // namespace GameCore

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1070
YieldTypes Utility::NameToYieldType(int name) {
    switch (static_cast<YieldTypes>(name)) {
    case YieldTypes::HASH_YIELD_FOOD: return YIELD_FOOD;
    case YieldTypes::HASH_YIELD_PRODUCTION: return YIELD_PRODUCTION;
    case YieldTypes::HASH_YIELD_GOLD: return YIELD_GOLD;
    case YieldTypes::HASH_YIELD_SCIENCE: return YIELD_SCIENCE;
    case YieldTypes::HASH_YIELD_CULTURE: return YIELD_CULTURE;
    case YieldTypes::HASH_YIELD_FAITH: return YIELD_FAITH;
    default: return YieldTypes::NO_YIELD;
    }
}

// Linux XP2 RVA 0x21f10f0
BeliefClassTypes Utility::NameToBeliefClassType(int beliefClassName) {
    switch (beliefClassName) {
    case static_cast<int>(0x0ce5068cu): return BeliefClassTypes::BELIEF_CLASS_ENHANCER;
    case static_cast<int>(0xe48fe0b5u): return BeliefClassTypes::BELIEF_CLASS_FOLLOWER;
    case static_cast<int>(0x2bff8a3fu): return BeliefClassTypes::BELIEF_CLASS_WORSHIP;
    case static_cast<int>(0xb1a49953u): return BeliefClassTypes::BELIEF_CLASS_FOUNDER;
    case static_cast<int>(0x7fa7256eu): return BeliefClassTypes::BELIEF_CLASS_PANTHEON;
    default: return BeliefClassTypes::NO_BELIEF_CLASS;
    }
}

// Linux XP2 RVA 0x21f1150
BeliefYieldTypes Utility::NameToBeliefYieldType(int beliefYieldType) {
    switch (beliefYieldType) {
    case static_cast<int>(0x2e0206b3u): return BeliefYieldTypes::BELIEF_YIELD_PER_CITY;
    case static_cast<int>(0x2bf0aa17u): return BeliefYieldTypes::BELIEF_YIELD_PER_FOLLOWER;
    case static_cast<int>(0x3d8939cau): return BeliefYieldTypes::BELIEF_YIELD_PER_FOREIGN_CITY;
    case static_cast<int>(0x4e39e7f2u): return BeliefYieldTypes::BELIEF_YIELD_PER_FOREIGN_FOLLOWER;
    case static_cast<int>(0xa3e7f7d6u): return BeliefYieldTypes::BELIEF_YIELD_PER_DISTRICT;
    case static_cast<int>(0x1786cfcau): return BeliefYieldTypes::BELIEF_YIELD_PER_CITY_WITH_WONDER;
    default: return BeliefYieldTypes::NO_BELIEF_YIELD;
    }
}

// Linux XP2 RVA 0x21f11b0
DiplomaticSourceTypes Utility::NameToDiplomaticSourceType(int diploSourceType) {
    switch (diploSourceType) {
    case static_cast<int>(0x20e42219u): return DiplomaticSourceTypes::DIPLO_SOURCE_ALL_NAMES;
    case static_cast<int>(0xc6126fc8u): return DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ONLY;
    case static_cast<int>(0x7196c02eu): return DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ONLY;
    case static_cast<int>(0x78bbc240u): return DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_ANCIENT;
    case static_cast<int>(0x169e89fau): return DiplomaticSourceTypes::DIPLO_SOURCE_MALE_ANCIENT;
    case static_cast<int>(0x67e74e9cu): return DiplomaticSourceTypes::DIPLO_SOURCE_FEMALE_MODERN;
    case static_cast<int>(0x29aa130bu): return DiplomaticSourceTypes::DIPLO_SOURCE_MALE_MODERN;
    default: return DiplomaticSourceTypes::NO_DIPLO_SOURCE;
    }
}

// Linux XP2 RVA 0x21f1230
CostProgressionModels Utility::NameToCostProgressionModel(int modelName) {
    switch (modelName) {
    case static_cast<int>(0xc3359851u): return CostProgressionModels::COST_PROGRESSION_EXP_COPIES_PLUS_TECH;
    case static_cast<int>(0x12897359u): return CostProgressionModels::COST_PROGRESSION_GAME_PROGRESS;
    case static_cast<int>(0xe8a4b88du): return CostProgressionModels::COST_PROGRESSION_CURRENT_COPIES;
    case static_cast<int>(0xb0746159u): return CostProgressionModels::COST_PROGRESSION_PREVIOUS_GROUP_COPIES;
    case static_cast<int>(0xe3b02906u): return CostProgressionModels::COST_PROGRESSION_NUM_OVER_AVG_PLUS_TECH;
    case static_cast<int>(0xf594ad38u): return CostProgressionModels::COST_PROGRESSION_NUM_UNDER_AVG_PLUS_TECH;
    case static_cast<int>(0x33b005a1u): return CostProgressionModels::COST_PROGRESSION_PREVIOUS_COPIES;
    case static_cast<int>(0x582cdfd9u): return CostProgressionModels::COST_PROGRESSION_ERA_FLAT;
    case static_cast<int>(0x20325b0cu): return CostProgressionModels::COST_PROGRESSION_NUM_CITIES_PLUS_TECH;
    default: return CostProgressionModels::NO_COST_PROGRESSION;
    }
}

// Linux XP2 RVA 0x21f12d0
DomainTypes Utility::NameToDomainType(int domainName) {
    switch (domainName) {
    case static_cast<int>(0x5397d46fu): return DomainTypes::DOMAIN_AIR;
    case static_cast<int>(0x44c22cdbu): return DomainTypes::DOMAIN_HOVER;
    case static_cast<int>(0xb6e1baacu): return DomainTypes::DOMAIN_LAND;
    case static_cast<int>(0xc03bbd2fu): return DomainTypes::DOMAIN_IMMOBILE;
    case static_cast<int>(0x643eada3u): return DomainTypes::DOMAIN_SEA;
    default: return DomainTypes::NO_DOMAIN;
    }
}

// Linux XP2 RVA 0x21f1320
FormationClassTypes Utility::NameToFormationClassType(int formationName) {
    switch (formationName) {
    case static_cast<int>(0x31b700cbu): return FormationClassTypes::FORMATION_CLASS_AIR;
    case static_cast<int>(0x9ad485f8u): return FormationClassTypes::FORMATION_CLASS_LAND_COMBAT;
    case static_cast<int>(0xc2510aa7u): return FormationClassTypes::FORMATION_CLASS_CIVILIAN;
    case static_cast<int>(0xfeeb5b2fu): return FormationClassTypes::FORMATION_CLASS_NAVAL;
    case static_cast<int>(0xf1c32241u): return FormationClassTypes::FORMATION_CLASS_SUPPORT;
    default: return FormationClassTypes::NO_FORMATION_CLASS;
    }
}

// Linux XP2 RVA 0x21f1380
PlunderTypes Utility::NameToPlunderType(int plunderName) {
    switch (plunderName) {
    case static_cast<int>(0xda2e0de6u): return PlunderTypes::PLUNDER_CULTURE;
    case static_cast<int>(0x3df735fbu): return PlunderTypes::PLUNDER_GOLD;
    case static_cast<int>(0x0b90a0a5u): return PlunderTypes::PLUNDER_SCIENCE;
    case static_cast<int>(0xc3e39b3au): return PlunderTypes::PLUNDER_FAITH;
    case static_cast<int>(0xd3765604u): return PlunderTypes::PLUNDER_HEAL;
    default: return PlunderTypes::NO_PLUNDER;
    }
}

// Linux XP2 RVA 0x21f13e0
GreatWorkSlotTypes Utility::NameToGreatWorkSlotType(int name) {
    switch (static_cast<GreatWorkSlotTypes>(name)) {
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_ART: return GREATWORKSLOT_ART;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_ARTIFACT: return GREATWORKSLOT_ARTIFACT;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_CATHEDRAL: return GREATWORKSLOT_CATHEDRAL;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_MUSIC: return GREATWORKSLOT_MUSIC;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_PALACE: return GREATWORKSLOT_PALACE;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_RELIC: return GREATWORKSLOT_RELIC;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_WRITING: return GREATWORKSLOT_WRITING;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_HERO: return GREATWORKSLOT_HERO;
    case GreatWorkSlotTypes::HASH_GREATWORKSLOT_PRODUCT: return GREATWORKSLOT_PRODUCT;
    default: return GreatWorkSlotTypes::NO_GREATWORKSLOT;
    }
}

// Linux XP2 RVA 0x21f14a0
GreatWorkObjectTypes Utility::NameToGreatWorkObjectType(int name) {
    switch (static_cast<GreatWorkObjectTypes>(name)) {
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_SCULPTURE: return GREATWORKOBJECT_SCULPTURE;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PORTRAIT: return GREATWORKOBJECT_PORTRAIT;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_LANDSCAPE: return GREATWORKOBJECT_LANDSCAPE;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIGIOUS: return GREATWORKOBJECT_RELIGIOUS;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_ARTIFACT: return GREATWORKOBJECT_ARTIFACT;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_WRITING: return GREATWORKOBJECT_WRITING;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_MUSIC: return GREATWORKOBJECT_MUSIC;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_RELIC: return GREATWORKOBJECT_RELIC;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_HERO: return GREATWORKOBJECT_HERO;
    case GreatWorkObjectTypes::HASH_GREATWORKOBJECT_PRODUCT: return GREATWORKOBJECT_PRODUCT;
    default: return GreatWorkObjectTypes::NO_GREATWORKOBJECTTYPE;
    }
}

// Linux XP2 RVA 0x21f1570
TourismSourceTypes Utility::NameToTourismSourceType(int tourismSourceType) {
    switch (tourismSourceType) {
    case static_cast<int>(0xd73035a6u): return TourismSourceTypes::TOURISMSOURCE_APPEAL;
    case static_cast<int>(0x0f2d98d8u): return TourismSourceTypes::TOURISMSOURCE_FOOD;
    case static_cast<int>(0x9cbcac7eu): return TourismSourceTypes::TOURISMSOURCE_GOLD;
    case static_cast<int>(0xade3d024u): return TourismSourceTypes::TOURISMSOURCE_SCIENCE;
    case static_cast<int>(0xaf913cfeu): return TourismSourceTypes::TOURISMSOURCE_PRODUCTION;
    case static_cast<int>(0x5e90a70cu): return TourismSourceTypes::TOURISMSOURCE_FAITH;
    case static_cast<int>(0x7c5d7d67u): return TourismSourceTypes::TOURISMSOURCE_CULTURE;
    default: return TourismSourceTypes::NO_TOURISMSOURCE;
    }
}

// Linux XP2 RVA 0x21f15f0
MilitaryFormationTypes Utility::NameToMilitaryFormationType(int militaryFormationType) {
    switch (militaryFormationType) {
    case static_cast<int>(0xa30096d7u): return MilitaryFormationTypes::CORPS_MILITARY_FORMATION;
    case static_cast<int>(0x55f026f3u): return MilitaryFormationTypes::ARMY_MILITARY_FORMATION;
    case static_cast<int>(0x36f9d4a2u): return MilitaryFormationTypes::STANDARD_MILITARY_FORMATION;
    default: return MilitaryFormationTypes::NO_MILITARY_FORMATION;
    }
}

// Linux XP2 RVA 0x21f1620
FreePowerSourceTypes Utility::NameToFreePowerSourceType(int freePowerSourceType) {
    switch (freePowerSourceType) {
    case static_cast<int>(0x408bfea3u): return FreePowerSourceTypes::FREE_POWER_SOURCE_GEOTHERMAL;
    case static_cast<int>(0x910c2a9fu): return FreePowerSourceTypes::FREE_POWER_SOURCE_SOLAR;
    case static_cast<int>(0xf20acca0u): return FreePowerSourceTypes::FREE_POWER_SOURCE_WATER;
    case static_cast<int>(0xa1f575f4u): return FreePowerSourceTypes::FREE_POWER_SOURCE_WIND;
    case static_cast<int>(0xff593bb0u): return FreePowerSourceTypes::FREE_POWER_SOURCE_MISC;
    default: return FreePowerSourceTypes::NO_FREE_POWER_SOURCE_TYPE;
    }
}

// Linux XP2 RVA 0x21f1680
ResourceUsageType Utility::NameToResourceUsageType(int resourceUsageType) {
    switch (resourceUsageType) {
    case static_cast<int>(0xcd4108beu): return ResourceUsageType::RESOURCE_USAGE_BUILDING;
    case static_cast<int>(0xd72e4156u): return ResourceUsageType::RESOURCE_USAGE_PROJECT;
    case static_cast<int>(0x579ccfefu): return ResourceUsageType::RESOURCE_USAGE_ROUTE;
    case static_cast<int>(0x8e18c5e2u): return ResourceUsageType::RESOURCE_USAGE_UNIT;
    default: return ResourceUsageType::NO_RESOURCE_USAGE_TYPE;
    }
}

// Linux XP2 RVA 0x21f16d0
DirectionTypes Utility::NameToDirectionType(int directionType) {
    switch (directionType) {
    case static_cast<int>(0xd5c38cb8u): return DirectionTypes::DIRECTION_NORTHEAST;
    case static_cast<int>(0x4aa783a4u): return DirectionTypes::DIRECTION_EAST;
    case static_cast<int>(0x4deb1710u): return DirectionTypes::DIRECTION_SOUTHEAST;
    case static_cast<int>(0xb0f220d8u): return DirectionTypes::DIRECTION_SOUTHWEST;
    case static_cast<int>(0xb7beb46cu): return DirectionTypes::DIRECTION_WEST;
    case static_cast<int>(0x28dabb70u): return DirectionTypes::DIRECTION_NORTHWEST;
    default: return DirectionTypes::NO_DIRECTION;
    }
}

// Linux XP2 RVA 0x21f1730
const char * Utility::GreatPersonActionAttachmentTargetTypeToName(const GreatPersonActionAttachmentTargetTypes attachmentTargetType) {
    switch (attachmentTargetType) {
    case GreatPersonActionAttachmentTargetTypes::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_PLAYER: return "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_PLAYER";
    case GreatPersonActionAttachmentTargetTypes::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_IN_TILE: return "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_IN_TILE";
    case GreatPersonActionAttachmentTargetTypes::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_WONDER_IN_TILE: return "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_DISTRICT_WONDER_IN_TILE";
    case GreatPersonActionAttachmentTargetTypes::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_GREATPERSON: return "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_GREATPERSON";
    case GreatPersonActionAttachmentTargetTypes::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_DOMAIN_MILITARY_IN_TILE: return "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_UNIT_DOMAIN_MILITARY_IN_TILE";
    case GreatPersonActionAttachmentTargetTypes::GREAT_PERSON_ACTION_ATTACHMENT_TARGET_CITY: return "GREAT_PERSON_ACTION_ATTACHMENT_TARGET_CITY";
    default: return "NO_GREAT_PERSON_ACTION_ATTACHMENT_TARGET";
    }
}

// Linux XP2 RVA 0x21f1750
bool Utility::IsResourceBonus(const ResourceTypes resource) {
    static const auto BONUS_RESOURCE = Utilities::MakeHash("RESOURCECLASS_BONUS");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == BONUS_RESOURCE;
}

// Linux XP2 RVA 0x21f17f0
bool Utility::IsResourceLuxury(const ResourceTypes resource) {
    static const auto LUXURY_RESOURCE = Utilities::MakeHash("RESOURCECLASS_LUXURY");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == LUXURY_RESOURCE;
}

// Linux XP2 RVA 0x21f1880
bool Utility::IsResourceStrategic(const ResourceTypes resource) {
    static const auto STRATEGIC_RESOURCE = Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == STRATEGIC_RESOURCE;
}

// Linux XP2 RVA 0x21f1910
bool Utility::IsResourceArtifact(const ResourceTypes resource) {
    static const auto ARTIFACT_RESOURCE = Utilities::MakeHash("RESOURCECLASS_ARTIFACT");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == ARTIFACT_RESOURCE;
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f19a0
bool Utility::IsResourceLeyline(const ResourceTypes resource) {
    static const auto ARTIFACT_LEYLINE = Utilities::MakeHash("RESOURCECLASS_LEY_LINE");
    if (resource == ResourceTypes::NO_RESOURCE) return false;
    const auto* row = Definitions::GetResourceDefinitions().At(static_cast<unsigned>(resource));
    return Utilities::MakeHash(row->GetResourceClassType()) == ARTIFACT_LEYLINE;
}

} // namespace GameCore::Definition
