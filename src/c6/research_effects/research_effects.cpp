#include "c6/research_effects/research_effects.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/great_people/great_people.hpp"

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
