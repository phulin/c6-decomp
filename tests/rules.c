// Probes on read-only rules and a private ballot run after the supplied fixture initializes an XP2 game.
#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define CALENDAR "_ZN8GameCore4Game8Calendar"
#define COMBAT "_ZN8GameCore5Rules6Combat8Instance"
#define ECONOMIC "_ZN8GameCore5Rules8Economic8Instance"
#define RESOLUTION "8GameCore8Congress10Resolution"
#define UTILITIES "_ZN8GameCore9Utilities"

int compare_catalog(void *module, FILE *out);

int compare_rules(void *module)
{
    unsigned (*hash)(const char *) = dlsym(RTLD_DEFAULT, "_ZN8GameCore8MakeHashEPKc");
    const void *(*get_rules)(void) = dlsym(module, "_ZN8GameCore5Rules8Economic3GetEv");
    typedef int (*Date)(int, unsigned, unsigned, unsigned);
    Date month = dlsym(module, CALENDAR "19GetTurnMonthForGameEiNS_13CalendarTypesENS_14GameSpeedTypesENS_8EraTypesE");
    Date year = dlsym(module, CALENDAR "18GetTurnYearForGameEiNS_13CalendarTypesENS_14GameSpeedTypesENS_8EraTypesE");
    int (*turn)(unsigned, int, int, unsigned, unsigned) =
        dlsym(module, CALENDAR "15GetTurnFromDateENS_13CalendarTypesEiiNS_14GameSpeedTypesENS_8EraTypesE");
    int (*threshold)(const void *, int) = dlsym(module, ECONOMIC "18GetGrowthThresholdEi");
    int (*food)(const void *, int) = dlsym(module, ECONOMIC "18GetFoodConsumptionEi");
    int (*needed)(const void *, int) = dlsym(module, ECONOMIC "18GetAmenitiesNeededEi");
    int (*happiness)(const void *, int) = dlsym(module, ECONOMIC "32GetHappinessFromSurplusAmenitiesEi");
    int32_t *(*modifier)(int32_t *, const void *, int) =
        dlsym(module, ECONOMIC "26GetHappinessGrowthModifierENS_14HappinessTypesE");
    // The Linux ABI passes these nontrivial Q8 values by address.
    int32_t *(*housing)(int32_t *, const void *, int) =
        dlsym(module, ECONOMIC "26GetHousingSurplusReductionEi");
    const void *(*get_combat)(void) = dlsym(module, "_ZN8GameCore5Rules6Combat3GetEv");
    int32_t *(*wounds)(int32_t *, const void *, int, int, int, void *) =
        dlsym(module, COMBAT "29GetStrengthReductionForDamageEiiiPNS_6Combat7ResultsE");
    int (*damage)(const void *, const int32_t *, const int32_t *, const int32_t *, const int32_t *, bool) =
        dlsym(module, COMBAT "25CalculateUnitVsUnitDamageE11FixedPointTILj8EES4_S4_S4_b");
    int (*remaining)(int, const int32_t *, const int32_t *) =
        dlsym(module, UTILITIES "16ComputeTurnsLeftEi11FixedPointTILj8EES2_");
    int (*percent)(int, const int32_t *) =
        dlsym(module, UTILITIES "22ComputePercentCompleteEi11FixedPointTILj8EE");
    int (*cost)(const void *, int) = dlsym(module, ECONOMIC "19GetFavorCostOfVotesEi");
    int (*limit)(const void *, int) = dlsym(module, ECONOMIC "20GetMaxVoteswithFavorEi");
    const void *(*get_player)(int) = dlsym(module, "_ZN8GameCore7Context7Globals9GetPlayerENS_11PlayerTypesE");
    const void *(*techs)(const void *) = dlsym(module, "_ZNK8GameCore6Player8Instance8GetTechsEv");
    const void *(*culture)(const void *) = dlsym(module, "_ZNK8GameCore6Player8Instance10GetCultureEv");
    int (*tech_percent)(const void *) = dlsym(module, "_ZNK8GameCore6Player5Techs26GetPercentCompleteAllTechsEv");
    int (*civic_percent)(const void *) = dlsym(module, "_ZNK8GameCore6Player7Culture27GetPercentCompleteAllCivicsEv");
    const void *(*parameters)(void) = dlsym(module, "_ZN8GameCore7Context7Globals13GetParametersEv");
    int (*game_escalation)(const void *) = dlsym(module, "_ZNK8GameCore4Game16GlobalParameters20GAME_COST_ESCALATIONEv");
    int (*escalate)(const void *, int, int, int, int, const void *) =
        dlsym(module, ECONOMIC "21ComputeCostEscalationENS_21CostProgressionModelsEiiiPKNS_6Player8InstanceE");
    int (*purchase)(const void *, int, int) =
        dlsym(module, ECONOMIC "39CalculatePurchaseCostFromProductionCostEiNS_10YieldTypesE");
    const int *gold = dlsym(module, "_ZN8GameCore10YIELD_GOLDE");
    const int *faith = dlsym(module, "_ZN8GameCore11YIELD_FAITHE");
    if (!get_player || !techs || !culture || !tech_percent || !civic_percent || !parameters ||
        !game_escalation || !escalate || !purchase || !gold || !faith)
        return 210;
    // Models 2–5 can re-enter model 1 with the player's research progress.
    const void *player = get_player(0);
    if (!player || !techs(player) || !culture(player) || !parameters() ||
        tech_percent(techs(player)) != 0 || civic_percent(culture(player)) != 0 ||
        game_escalation(parameters()) != 1000)
        return 211;
    void (*construct)(void *) = dlsym(module, "_ZN" RESOLUTION "C1Ev");
    void (*destroy)(void *) = dlsym(module, "_ZN" RESOLUTION "D2Ev");
    void (*reset)(void *, bool) = dlsym(module, "_ZN" RESOLUTION "5ResetEb");
    bool (*set)(void *, int, int) = dlsym(module, "_ZN" RESOLUTION "14SetPlayerVotesENS_11PlayerTypesEi");
    int (*votes)(const void *, int) = dlsym(module, "_ZNK" RESOLUTION "14GetPlayerVotesENS_11PlayerTypesE");
    int (*total)(const void *) = dlsym(module, "_ZNK" RESOLUTION "13GetTotalVotesEv");
    if (!cost || !limit || !construct || !destroy || !reset || !set || !votes || !total)
        return 209;
    if (!hash || !get_rules || !month || !year || !turn || !threshold || !food ||
        !needed || !happiness || !modifier || !housing || !remaining || !percent)
        return 201;

    if (!get_combat || !wounds || !damage)
        return 217;
    const void *combat = get_combat();
    const void *rules = get_rules();
    const unsigned calendar = hash("CALENDAR_STANDARD");
    const unsigned speed = hash("GAMESPEED_STANDARD");
    const unsigned era = hash("ERA_ANCIENT");
    const char *path = getenv("C6_RULES_RESULTS");
    if (!path || !rules || !combat)
        return 202;
    FILE *out = fopen(path, "wx");
    if (!out)
        return 203;

    // XP2 DWARF, GameCore::Congress::Resolution, World_Congress_Resolutions.h:692.
    _Alignas(8) unsigned char ballot[536];
    construct(ballot);
    int kind, a;
    int32_t b, c, reduction;
    int fields;
    while ((fields = scanf("%d%d%d%d", &kind, &a, &b, &c)) == 4) {
        switch (kind) {
        case 1:
            fprintf(out, "%d %d\n", month(a, calendar, speed, era), year(a, calendar, speed, era));
            break;
        case 2:
            fprintf(out, "%d\n", turn(calendar, a, b, speed, era));
            break;
        case 3: {
            if (a < 1 || a > 1000 || housing(&reduction, rules, b) != &reduction)
                return 204;
            const int level = happiness(rules, c);
            int32_t change;
            if (modifier(&change, rules, level) != &change)
                return 208;
            fprintf(out, "%d %d %d %d %d %d\n", threshold(rules, a), food(rules, a), reduction,
                    needed(rules, a), level, change);
            break;
        }
        case 4:
            if (a > 0 && ((uint32_t)a << 8) == 0)
                return 205;
            fprintf(out, "%d %d\n", remaining(a, &b, &c), percent(a, &b));
            break;
        case 5:
            fprintf(out, "%d %d\n", cost(rules, a), limit(rules, b));
            break;
        case 6: {
            bool accepted = false;
            if (c == 0)
                accepted = set(ballot, a, b);
            else
                reset(ballot, c == 2);
            fprintf(out, "%d %d %d", accepted, votes(ballot, a), total(ballot));
            for (int i = 0; i < 64; ++i)
                fprintf(out, " %d", votes(ballot, i));
            fputc('\n', out);
            break;
        }
        case 7:
            if (wounds(&reduction, combat, a, b, c, NULL) != &reduction)
                return 218;
            fprintf(out, "%d\n", reduction);
            break;
        case 8: {
            const int32_t zero = 0;
            fprintf(out, "%d %d\n", damage(combat, &a, &b, &c, &zero, true),
                    damage(combat, &c, &zero, &a, &b, true));
            break;
        }
        case 10: case 11: case 12: case 13: case 14: case 15: case 16: case 18: {
            const int production = escalate(rules, kind - 10, a, b, c, player);
            fprintf(out, "%d %d %d\n", production, purchase(rules, production, *gold),
                    purchase(rules, production, *faith));
            break;
        }
        default:
            return 206;
        }
    }
    destroy(ballot);
    int result = compare_catalog(module, out);
    if (result) return result;
    return fields == EOF && feof(stdin) && !ferror(stdin) && !ferror(out) && !fclose(out) ? 0 : 207;
}
