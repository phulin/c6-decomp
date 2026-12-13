#include "c6/research_effects.hpp"
#include "c6/player_effects.hpp"
#include "c6/great_people.hpp"

namespace c6::research_effects {
namespace {
using player_effects::AsInt;

Id negate(Id amount) {
    return static_cast<Id>(0u - static_cast<std::uint32_t>(amount));
}
} // namespace

// Linux XP2 RVA 0x23adfb0
bool GrantBoostWithGreatPerson::Initialize(Id type, bool technology, bool others) {
    tech_boost = technology;
    other_players = others;
    person_class = type;
    return true;
}

// Linux XP2 RVA 0x23ae080
bool GrantBoostWithGreatPerson::Apply(great_people::GreatPeoplePoints& player) const {
    player.AddGreatPersonEarnedBoost(person_class, tech_boost, other_players);
    return true;
}

// Linux XP2 RVA 0x23ae0b0
bool GrantBoostWithGreatPerson::Remove(great_people::GreatPeoplePoints& player) const {
    player.RemoveGreatPersonEarnedBoost(person_class, tech_boost, other_players);
    return true;
}

// Linux XP2 RVA 0x2431780
bool AdjustCivicBoost::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2432a20
bool AdjustTechnologyBoost::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23499f0
bool AdjustCivicBoost::Initialize(const Object& context, const Arguments& args) {
    owner = context;
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x2349ac0
void AdjustCivicBoost::AttachModifier(Id) const {}

// Linux XP2 RVA 0x2349ad0
void AdjustCivicBoost::DetachModifier(Id) const {}

// Linux XP2 RVA 0x2349ae0
void AdjustCivicBoost::BeforeUpdate(Id) const {}

// Linux XP2 RVA 0x2349af0
void AdjustCivicBoost::AfterUpdate(Id) const {}

// Linux XP2 RVA 0x2349b00
bool AdjustCivicBoost::Apply(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->culture.ChangeModifiedBoost(amount);
    return true;
}

// Linux XP2 RVA 0x2349b40
bool AdjustCivicBoost::Remove(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->culture.ChangeModifiedBoost(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2354600
bool AdjustTechnologyBoost::Initialize(const Object& context, const Arguments& args) {
    owner = context;
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23546e0
void AdjustTechnologyBoost::AttachModifier(Id) const {}

// Linux XP2 RVA 0x23546f0
void AdjustTechnologyBoost::DetachModifier(Id) const {}

// Linux XP2 RVA 0x2354700
void AdjustTechnologyBoost::BeforeUpdate(Id) const {}

// Linux XP2 RVA 0x2354710
void AdjustTechnologyBoost::AfterUpdate(Id) const {}

// Linux XP2 RVA 0x2354720
bool AdjustTechnologyBoost::Apply(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->techs.ChangeModifiedBoost(amount);
    return true;
}

// Linux XP2 RVA 0x2354760
bool AdjustTechnologyBoost::Remove(const Resolve& resolve) const {
    if (auto* player = resolve(owner)) player->techs.ChangeModifiedBoost(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c700
bool AdjustFreeCivicBoostWonderEra::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234c780
bool AdjustFreeCivicBoostWonderEra::Apply(Player& player) const {
    player.culture.ChangeFreeCivicBoostWonderEra(amount);
    return true;
}

// Linux XP2 RVA 0x234c7a0
bool AdjustFreeCivicBoostWonderEra::Remove(Player& player) const {
    player.culture.ChangeFreeCivicBoostWonderEra(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c7c0
bool AdjustFreeCivicBoostWonderEra::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x234c8e0
bool AdjustFreeTechBoostWonderEra::Initialize(const Arguments& args) {
    amount = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234c960
bool AdjustFreeTechBoostWonderEra::Apply(Player& player) const {
    player.techs.ChangeFreeTechBoostWonderEra(amount);
    return true;
}

// Linux XP2 RVA 0x234c980
bool AdjustFreeTechBoostWonderEra::Remove(Player& player) const {
    player.techs.ChangeFreeTechBoostWonderEra(negate(amount));
    return true;
}

// Linux XP2 RVA 0x234c9a0
bool AdjustFreeTechBoostWonderEra::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x236bcf0
bool GrantPlayerRandomCivic::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x236bd70
bool GrantPlayerRandomCivic::Apply(Player* player) const {
    if (!player) return false;
    player->culture.GrantRandomCivics(player->civics, count, player->gameplay, player->turn);
    return true;
}

// Linux XP2 RVA 0x236bdb0
bool GrantPlayerRandomCivic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bde0
bool GrantPlayerRandomTechnology::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x236be60
bool GrantPlayerRandomTechnology::Apply(Player* player) const {
    if (!player) return false;
    player->techs.GrantRandomTechs(player->technologies, count, player->gameplay, player->effects);
    return true;
}

// Linux XP2 RVA 0x236bea0
bool GrantPlayerRandomTechnology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236bfb0
bool GrantPlayerSpecificTechBoostGreatPerson::Initialize(const Object& context, const Arguments& args) {
    tech = args.tech_type;
    grant_tech_if_boosted = args.grant_tech_if_boosted;
    owner = context;
    return true;
}

// Linux XP2 RVA 0x236c0a0
void GrantPlayerSpecificTechBoostGreatPerson::AttachModifier(Id) const {}

// Linux XP2 RVA 0x236c0b0
void GrantPlayerSpecificTechBoostGreatPerson::DetachModifier(Id) const {}

// Linux XP2 RVA 0x236c0c0
void GrantPlayerSpecificTechBoostGreatPerson::BeforeUpdate(Id) const {}

// Linux XP2 RVA 0x236c0d0
void GrantPlayerSpecificTechBoostGreatPerson::AfterUpdate(Id) const {}

// Linux XP2 RVA 0x236c0e0
bool GrantPlayerSpecificTechBoostGreatPerson::Apply(const Resolve& resolve) const {
    auto* player = resolve(owner);
    if (!player) return false;
    auto& techs = player->techs;
    const auto& game = player->technologies;
    if (grant_tech_if_boosted && techs.HasBoostBeenTriggered(game, tech)) {
        if (!techs.HasTech(game, tech)) {
            const auto cost = static_cast<std::uint32_t>(techs.GetResearchCost(game, tech));
            techs.SetResearchProgress(game, tech, static_cast<Id>(cost << 8), player->effects);
        }
    } else {
        techs.TriggerBoost(game, tech, 3, player->effects);
    }
    return false;
}

// Linux XP2 RVA 0x236c1a0
bool GrantPlayerSpecificTechBoostGreatPerson::Remove(const Resolve&) const { return false; }

// Linux XP2 RVA 0x236c1b0
bool GrantPlayerSpecificTechBoostGreatPerson::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c210
bool GrantPlayerSpecificTechnology::Initialize(const Arguments& args) {
    tech = args.tech_type;
    return true;
}

// Linux XP2 RVA 0x236c280
bool GrantPlayerSpecificTechnology::Apply(Player& player) const {
    if (!player.techs.HasTech(player.technologies, tech)) {
        player.techs.SetTech(player.technologies, tech, true, player.effects);
    }
    return false;
}

// Linux XP2 RVA 0x236c2d0
bool GrantPlayerSpecificTechnology::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x236c2e0
bool GrantPlayerSpecificTechnology::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2369ae0
bool GrantAllTechnologyBoostByEra::Initialize(const Arguments& args) {
    first = args.start_era_type;
    last = args.end_era_type;
    return true;
}

// Linux XP2 RVA 0x2369b90
bool GrantAllTechnologyBoostByEra::Apply(Player& player) const {
    player.techs.GrantAllBoostsByEra(player.technologies, first, last, player.effects);
    return false;
}

// Linux XP2 RVA 0x2369bb0
bool GrantAllTechnologyBoostByEra::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x2369bc0
bool GrantAllTechnologyBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236c9d0
bool GrantRandomCivicBoostByEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    first = args.start_era_type;
    last = args.end_era_type;
    return true;
}

// Linux XP2 RVA 0x236cac0
bool GrantRandomCivicBoostByEra::Apply(Player& player) const {
    player.culture.GrantRandomBoostsByEra(player.civics, count, first, last, player.gameplay);
    return false;
}

// Linux XP2 RVA 0x236caf0
bool GrantRandomCivicBoostByEra::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x236cb00
bool GrantRandomCivicBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ccd0
bool GrantRandomTechnologyBoostByEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    first = args.start_era_type;
    last = args.end_era_type;
    return true;
}

// Linux XP2 RVA 0x236cdc0
bool GrantRandomTechnologyBoostByEra::Apply(Player& player) const {
    player.techs.GrantRandomBoostsByEra(player.technologies, count, first, last,
        player.gameplay, player.effects);
    return false;
}

// Linux XP2 RVA 0x236cdf0
bool GrantRandomTechnologyBoostByEra::Remove(Player&) const { return false; }

// Linux XP2 RVA 0x236ce00
bool GrantRandomTechnologyBoostByEra::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236cb30
bool GrantRandomCivicBoostsOnNewEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    immediate = args.apply_immediately;
    return true;
}

// Linux XP2 RVA 0x236cbe0
bool GrantRandomCivicBoostsOnNewEra::Apply(Player& player) const {
    player.culture.SetNumFreeCivicBoostOnNewEra(player.civics, count, immediate,
        player.era, player.gameplay);
    return true;
}

// Linux XP2 RVA 0x236cc00
bool GrantRandomCivicBoostsOnNewEra::Remove(Player& player) const {
    player.culture.SetNumFreeCivicBoostOnNewEra(player.civics, negate(count), false,
        player.era, player.gameplay);
    return true;
}

// Linux XP2 RVA 0x236ce30
bool GrantRandomTechnologyBoostsOnNewEra::Initialize(const Arguments& args) {
    count = AsInt(args.amount_q8);
    immediate = args.apply_immediately;
    return true;
}

// Linux XP2 RVA 0x236cee0
bool GrantRandomTechnologyBoostsOnNewEra::Apply(Player& player) const {
    player.techs.SetNumFreeTechBoostOnNewEra(player.technologies, count, immediate,
        player.era, player.gameplay, player.effects);
    return true;
}

// Linux XP2 RVA 0x236cf00
bool GrantRandomTechnologyBoostsOnNewEra::Remove(Player& player) const {
    player.techs.SetNumFreeTechBoostOnNewEra(player.technologies, negate(count), false,
        player.era, player.gameplay, player.effects);
    return true;
}

} // namespace c6::research_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCivicBoost
// XP2 pending 0x247f840
c6::research_effects::AdjustCivicBoost::AdjustCivicBoost() {
    throw "TODO: reconstruct 0x247f840";
}
// XP2 pending 0x2431790
c6::research_effects::AdjustCivicBoost::~AdjustCivicBoost() {
    throw "TODO: reconstruct 0x2431790";
}
// XP2 pending 0x24317b0
c6::research_effects::AdjustCivicBoost::~AdjustCivicBoost() {
    throw "TODO: reconstruct 0x24317b0";
}
// XP2 pending 0x23499d0
const char * c6::research_effects::AdjustCivicBoost::GetTypeName() {
    throw "TODO: reconstruct 0x23499d0";
}
// XP2 pending 0x23499e0
void c6::research_effects::AdjustCivicBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23499e0";
}
// XP2 pending 0x2349b80
void c6::research_effects::AdjustCivicBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2349b80";
}
// XP2 pending 0x2349b90
bool c6::research_effects::AdjustCivicBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x2349b90";
}
// XP2 pending 0x2349ba0
bool c6::research_effects::AdjustCivicBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x2349ba0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeCivicBoostWonderEra
// XP2 pending 0x2431ce0
c6::research_effects::AdjustFreeCivicBoostWonderEra::~AdjustFreeCivicBoostWonderEra() {
    throw "TODO: reconstruct 0x2431ce0";
}
// XP2 pending 0x248b520
c6::research_effects::AdjustFreeCivicBoostWonderEra::AdjustFreeCivicBoostWonderEra() {
    throw "TODO: reconstruct 0x248b520";
}
// XP2 pending 0x234c6e0
const char * c6::research_effects::AdjustFreeCivicBoostWonderEra::GetTypeName() {
    throw "TODO: reconstruct 0x234c6e0";
}
// XP2 pending 0x234c6f0
void c6::research_effects::AdjustFreeCivicBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c6f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFreeTechBoostWonderEra
// XP2 pending 0x2431d20
c6::research_effects::AdjustFreeTechBoostWonderEra::~AdjustFreeTechBoostWonderEra() {
    throw "TODO: reconstruct 0x2431d20";
}
// XP2 pending 0x248bfe0
c6::research_effects::AdjustFreeTechBoostWonderEra::AdjustFreeTechBoostWonderEra() {
    throw "TODO: reconstruct 0x248bfe0";
}
// XP2 pending 0x234c8c0
const char * c6::research_effects::AdjustFreeTechBoostWonderEra::GetTypeName() {
    throw "TODO: reconstruct 0x234c8c0";
}
// XP2 pending 0x234c8d0
void c6::research_effects::AdjustFreeTechBoostWonderEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234c8d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustTechnologyBoost
// XP2 pending 0x24acf60
c6::research_effects::AdjustTechnologyBoost::AdjustTechnologyBoost() {
    throw "TODO: reconstruct 0x24acf60";
}
// XP2 pending 0x2432a30
c6::research_effects::AdjustTechnologyBoost::~AdjustTechnologyBoost() {
    throw "TODO: reconstruct 0x2432a30";
}
// XP2 pending 0x2432a50
c6::research_effects::AdjustTechnologyBoost::~AdjustTechnologyBoost() {
    throw "TODO: reconstruct 0x2432a50";
}
// XP2 pending 0x23545e0
const char * c6::research_effects::AdjustTechnologyBoost::GetTypeName() {
    throw "TODO: reconstruct 0x23545e0";
}
// XP2 pending 0x23545f0
void c6::research_effects::AdjustTechnologyBoost::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23545f0";
}
// XP2 pending 0x23547a0
void c6::research_effects::AdjustTechnologyBoost::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23547a0";
}
// XP2 pending 0x23547b0
bool c6::research_effects::AdjustTechnologyBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x23547b0";
}
// XP2 pending 0x23547c0
bool c6::research_effects::AdjustTechnologyBoost::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x23547c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAllTechnologyBoostByEra
// XP2 pending 0x2434370
c6::research_effects::GrantAllTechnologyBoostByEra::~GrantAllTechnologyBoostByEra() {
    throw "TODO: reconstruct 0x2434370";
}
// XP2 pending 0x24e2460
c6::research_effects::GrantAllTechnologyBoostByEra::GrantAllTechnologyBoostByEra() {
    throw "TODO: reconstruct 0x24e2460";
}
// XP2 pending 0x2369ac0
const char * c6::research_effects::GrantAllTechnologyBoostByEra::GetTypeName() {
    throw "TODO: reconstruct 0x2369ac0";
}
// XP2 pending 0x2369ad0
void c6::research_effects::GrantAllTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369ad0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantBoostWithGreatPerson
// XP2 pending 0x2436d10
c6::research_effects::GrantBoostWithGreatPerson::~GrantBoostWithGreatPerson() {
    throw "TODO: reconstruct 0x2436d10";
}
// XP2 pending 0x25a09b0
c6::research_effects::GrantBoostWithGreatPerson::GrantBoostWithGreatPerson() {
    throw "TODO: reconstruct 0x25a09b0";
}
// XP2 pending 0x23adf90
const char * c6::research_effects::GrantBoostWithGreatPerson::GetTypeName() {
    throw "TODO: reconstruct 0x23adf90";
}
// XP2 pending 0x23adfa0
void c6::research_effects::GrantBoostWithGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23adfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerRandomCivic
// XP2 pending 0x24346b0
c6::research_effects::GrantPlayerRandomCivic::~GrantPlayerRandomCivic() {
    throw "TODO: reconstruct 0x24346b0";
}
// XP2 pending 0x24ea1d0
c6::research_effects::GrantPlayerRandomCivic::GrantPlayerRandomCivic() {
    throw "TODO: reconstruct 0x24ea1d0";
}
// XP2 pending 0x236bcd0
const char * c6::research_effects::GrantPlayerRandomCivic::GetTypeName() {
    throw "TODO: reconstruct 0x236bcd0";
}
// XP2 pending 0x236bce0
void c6::research_effects::GrantPlayerRandomCivic::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236bce0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerRandomTechnology
// XP2 pending 0x24346d0
c6::research_effects::GrantPlayerRandomTechnology::~GrantPlayerRandomTechnology() {
    throw "TODO: reconstruct 0x24346d0";
}
// XP2 pending 0x24ea730
c6::research_effects::GrantPlayerRandomTechnology::GrantPlayerRandomTechnology() {
    throw "TODO: reconstruct 0x24ea730";
}
// XP2 pending 0x236bdc0
const char * c6::research_effects::GrantPlayerRandomTechnology::GetTypeName() {
    throw "TODO: reconstruct 0x236bdc0";
}
// XP2 pending 0x236bdd0
void c6::research_effects::GrantPlayerRandomTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236bdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerSpecificTechBoostGreatPerson
// XP2 pending 0x24eb1f0
c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GrantPlayerSpecificTechBoostGreatPerson() {
    throw "TODO: reconstruct 0x24eb1f0";
}
// XP2 pending 0x24eb240
c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::~GrantPlayerSpecificTechBoostGreatPerson() {
    throw "TODO: reconstruct 0x24eb240";
}
// XP2 pending 0x236bf90
const char * c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetTypeName() {
    throw "TODO: reconstruct 0x236bf90";
}
// XP2 pending 0x236bfa0
void c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236bfa0";
}
// XP2 pending 0x236c1c0
void c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x236c1c0";
}
// XP2 pending 0x236c1d0
bool c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x236c1d0";
}
// XP2 pending 0x236c1e0
bool c6::research_effects::GrantPlayerSpecificTechBoostGreatPerson::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x236c1e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPlayerSpecificTechnology
// XP2 pending 0x2434710
c6::research_effects::GrantPlayerSpecificTechnology::~GrantPlayerSpecificTechnology() {
    throw "TODO: reconstruct 0x2434710";
}
// XP2 pending 0x24eb770
c6::research_effects::GrantPlayerSpecificTechnology::GrantPlayerSpecificTechnology() {
    throw "TODO: reconstruct 0x24eb770";
}
// XP2 pending 0x236c1f0
const char * c6::research_effects::GrantPlayerSpecificTechnology::GetTypeName() {
    throw "TODO: reconstruct 0x236c1f0";
}
// XP2 pending 0x236c200
void c6::research_effects::GrantPlayerSpecificTechnology::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236c200";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomCivicBoostByEra
// XP2 pending 0x24347e0
c6::research_effects::GrantRandomCivicBoostByEra::~GrantRandomCivicBoostByEra() {
    throw "TODO: reconstruct 0x24347e0";
}
// XP2 pending 0x24ed460
c6::research_effects::GrantRandomCivicBoostByEra::GrantRandomCivicBoostByEra() {
    throw "TODO: reconstruct 0x24ed460";
}
// XP2 pending 0x236c920
const char * c6::research_effects::GrantRandomCivicBoostByEra::GetTypeName() {
    throw "TODO: reconstruct 0x236c920";
}
// XP2 pending 0x236c930
void c6::research_effects::GrantRandomCivicBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236c930";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomCivicBoostsOnNewEra
// XP2 pending 0x2434800
c6::research_effects::GrantRandomCivicBoostsOnNewEra::~GrantRandomCivicBoostsOnNewEra() {
    throw "TODO: reconstruct 0x2434800";
}
// XP2 pending 0x24ed9c0
c6::research_effects::GrantRandomCivicBoostsOnNewEra::GrantRandomCivicBoostsOnNewEra() {
    throw "TODO: reconstruct 0x24ed9c0";
}
// XP2 pending 0x236cb10
const char * c6::research_effects::GrantRandomCivicBoostsOnNewEra::GetTypeName() {
    throw "TODO: reconstruct 0x236cb10";
}
// XP2 pending 0x236cb20
void c6::research_effects::GrantRandomCivicBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236cb20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomTechnologyBoostByEra
// XP2 pending 0x2434820
c6::research_effects::GrantRandomTechnologyBoostByEra::~GrantRandomTechnologyBoostByEra() {
    throw "TODO: reconstruct 0x2434820";
}
// XP2 pending 0x24edf20
c6::research_effects::GrantRandomTechnologyBoostByEra::GrantRandomTechnologyBoostByEra() {
    throw "TODO: reconstruct 0x24edf20";
}
// XP2 pending 0x236cc20
const char * c6::research_effects::GrantRandomTechnologyBoostByEra::GetTypeName() {
    throw "TODO: reconstruct 0x236cc20";
}
// XP2 pending 0x236cc30
void c6::research_effects::GrantRandomTechnologyBoostByEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236cc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRandomTechnologyBoostsOnNewEra
// XP2 pending 0x2434840
c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::~GrantRandomTechnologyBoostsOnNewEra() {
    throw "TODO: reconstruct 0x2434840";
}
// XP2 pending 0x24ee480
c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::GrantRandomTechnologyBoostsOnNewEra() {
    throw "TODO: reconstruct 0x24ee480";
}
// XP2 pending 0x236ce10
const char * c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::GetTypeName() {
    throw "TODO: reconstruct 0x236ce10";
}
// XP2 pending 0x236ce20
void c6::research_effects::GrantRandomTechnologyBoostsOnNewEra::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236ce20";
}
#endif // XP2 scaffold
