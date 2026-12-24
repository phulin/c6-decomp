#include "Host/Scripting/WorldCongress.hpp"

#include <cstring>
#include <initializer_list>

namespace Host::Scripting::WorldCongress {

namespace {

// Lua string equality with nil on the left: a NULL column never matches.
bool Is(const char* value, const char* expected) {
    return value && std::strcmp(value, expected) == 0;
}

template<class Rows>
Hashes Select(const Rows& rows, std::initializer_list<const char*> types) {
    Hashes result;
    for (const auto& row : rows)
        for (const char* type : types)
            if (Is(row.type, type)) result.push_back(row.hash);
    return result;
}

const char* const kEvents[] = {
    "CanUseResolutions",
    "WC_Validate_LuxuryBan",
    "WC_Validate_PowerResourceBan",
    "WC_Validate_YieldBan",
    "WC_Validate_PowerBuilding",
    "WC_ValidateGovernanceDoctrine",
    "WC_Validate_GreatWorkObjects",
    "WC_Validate_PolicyTreaty",
    "WC_Validate_WorldIdeology",
    "WC_Validate_UrbanDevelopment",
    "WC_Validate_BorderControl",
    "WC_Validate_MigrationTreaty",
    "WC_Validate_PublicWorks",
    "WC_Validate_Patronage",
    "WC_Validate_DeforestationFeature",
    "WC_Validate_ArmsControlTreaty",
    "WC_Validate_TradeTreaty",
    "WC_Validate_DiploVictory",
    "WC_Validate_ESPIONAGE_PACT",
    "WC_Validate_MILITARY_ADVISORY",
};

} // namespace

bool Script::Handles(const char* event) {
    if (!event) return false;
    for (const char* name : kEvents)
        if (std::strcmp(event, name) == 0) return true;
    return false;
}

// Luxury resources with a positive land or sea frequency that are on the map.
Hashes Script::MapLuxuries() const {
    Hashes result;
    for (const auto& row : m_game.Resources()) {
        if (Is(row.resourceClass, "RESOURCECLASS_LUXURY") && (row.frequency > 0 || row.seaFrequency > 0)) {
            if (m_game.MapResourceCount(row.hash) > 0) result.push_back(row.hash);
        }
    }
    return result;
}

std::optional<Hashes> Script::CanUseResolutions(const Hashes& resolutions) {
    const auto worldReligion = m_game.FindResolution("WC_RES_WORLD_RELIGION");
    const auto diploVictory = m_game.FindResolution("WC_RES_DIPLOVICTORY");
    const auto luxuryBan = m_game.FindResolution("WC_RES_LUXURY");

    Hashes allowed;
    for (Hash v : resolutions) {
        if (worldReligion && v == *worldReligion) {
            // Check if there is at least one religion.
            const auto religions = m_game.ReligionCount();
            if (!religions) return std::nullopt; // Indexing a nil Game.GetReligion() raises.
            if (*religions > 0) allowed.push_back(v);
        } else if (diploVictory && v == *diploVictory) {
            // Check if the victory type is enabled.
            if (m_game.IsVictoryEnabled("VICTORY_DIPLOMATIC")) allowed.push_back(v);
        } else if (luxuryBan && v == *luxuryBan) {
            // Check if there are any luxury resources in the game.
            if (!MapLuxuries().empty()) allowed.push_back(v);
        } else {
            allowed.push_back(v);
        }
    }
    return allowed;
}

// Alive majors the player has met, and the player itself, in alive order.
// Shared by the border, migration, arms, trade and diplomatic victory handlers.
std::optional<Hashes> Script::MetPlayers(int player) const {
    if (player < 0 || player >= 64) return std::nullopt; // Players[playerId] is nil.
    const auto players = m_game.AliveMajors();
    const bool diplomacy = m_game.HasDiplomacy(player);
    Hashes result;
    for (int id : players) {
        if (!diplomacy) return std::nullopt; // pDiplomacy:HasMet on nil raises.
        if (m_game.HasMet(player, id) || id == player) result.push_back(static_cast<Hash>(id));
    }
    return result;
}

std::optional<Hashes> Script::PolicyTreaty(int player) const {
    if (player < 0 || player >= 64) return std::nullopt;
    Hashes result;
    if (m_game.HasCulture(player)) {
        for (Hash policy : m_game.Policies())
            if (m_game.IsPolicyUnlocked(player, policy) && !m_game.IsPolicyObsolete(player, policy))
                result.push_back(policy);
    }
    return result;
}

std::optional<Hashes> Script::UrbanDevelopment() {
    if (!m_cache.districts) {
        m_cache.districts = Select(m_game.Districts(), {
            "DISTRICT_CITY_CENTER", "DISTRICT_HOLY_SITE", "DISTRICT_CAMPUS", "DISTRICT_ENCAMPMENT",
            "DISTRICT_HARBOR", "DISTRICT_AERODROME", "DISTRICT_COMMERCIAL_HUB",
            "DISTRICT_ENTERTAINMENT_COMPLEX", "DISTRICT_THEATER", "DISTRICT_INDUSTRIAL_ZONE",
            "DISTRICT_GOVERNMENT", "DISTRICT_WATER_ENTERTAINMENT_COMPLEX",
            "DISTRICT_DIPLOMATIC_QUARTER", "DISTRICT_PRESERVE"});
    }

    // Build a second list including only those districts which are
    // applicable in the current era.
    const auto era = m_game.CurrentEraChronology();
    if (!era) return std::nullopt;
    Hashes result;
    for (Hash hash : *m_cache.districts) {
        const auto district = m_game.FindDistrict(hash);
        if (!district) return std::nullopt;
        bool allowed = true;
        if (district->prereqCivic && *district->prereqCivic) {
            const auto other = m_game.CivicEraChronology(district->prereqCivic);
            if (!other) return std::nullopt;
            if (*other > *era) allowed = false;
        }
        if (district->prereqTech && *district->prereqTech) {
            const auto other = m_game.TechEraChronology(district->prereqTech);
            if (!other) return std::nullopt;
            if (*other > *era) allowed = false;
        }
        if (allowed) result.push_back(hash);
    }
    return result;
}

std::optional<Hashes> Script::Patronage() const {
    if (!m_game.HasGreatPeople()) return std::nullopt; // Returns before assigning.
    Hashes result;
    int index = 0;
    for (Hash hash : m_game.GreatPersonClasses()) {
        if (m_game.IsClassAvailable(index)) result.push_back(hash);
        ++index;
    }
    return result;
}

std::optional<Hashes> Script::Call(const char* event, int player, const Hashes& list) {
    if (!event) return std::nullopt;
    const auto is = [event](const char* name) { return std::strcmp(event, name) == 0; };
    // Lists computed once per script state. A handler that is never called
    // leaves its cache unset, even when the list would be empty.
    const auto cached = [](std::optional<Hashes>& cache, auto build) -> std::optional<Hashes> {
        if (!cache) cache = build();
        return *cache;
    };

    if (is("CanUseResolutions")) return CanUseResolutions(list);
    if (is("WC_Validate_LuxuryBan"))
        return cached(m_cache.luxury, [&] { return MapLuxuries(); });
    if (is("WC_Validate_PowerResourceBan")) {
        return cached(m_cache.power, [&] {
            // Resources has no PowerProvided column in XP2. The script reads
            // nil there, and nil ~= 0, so every consumed resource is kept.
            Hashes result;
            for (Hash type : m_game.ResourceConsumption())
                if (const auto resource = m_game.FindResource(type)) result.push_back(*resource);
            return result;
        });
    }
    if (is("WC_Validate_YieldBan")) {
        return cached(m_cache.yields, [&] {
            return Select(m_game.Yields(), {"YIELD_PRODUCTION", "YIELD_GOLD", "YIELD_FAITH"});
        });
    }
    if (is("WC_Validate_PowerBuilding")) {
        return cached(m_cache.powerBuildings, [&] {
            return Select(m_game.Buildings(), {"BUILDING_COAL_POWER_PLANT", "BUILDING_FOSSIL_FUEL_POWER_PLANT",
                                               "BUILDING_POWER_PLANT"});
        });
    }
    if (is("WC_ValidateGovernanceDoctrine")) {
        return cached(m_cache.governors, [&] {
            Hashes result;
            for (const auto& row : m_game.Governors())
                if (!row.traitType) result.push_back(row.hash);
            return result;
        });
    }
    if (is("WC_Validate_GreatWorkObjects")) return std::nullopt; // No filtering.
    if (is("WC_Validate_PolicyTreaty")) return PolicyTreaty(player);
    if (is("WC_Validate_WorldIdeology")) {
        return cached(m_cache.wildcardGovernments, [&] {
            // Only permit governments that contain wildcard slots by default.
            Hashes result;
            for (const auto& row : m_game.Governments()) {
                for (const char* slot : row.slotTypes) {
                    if (Is(slot, "SLOT_WILDCARD")) {
                        result.push_back(row.hash);
                        break;
                    }
                }
            }
            return result;
        });
    }
    if (is("WC_Validate_UrbanDevelopment")) return UrbanDevelopment();
    if (is("WC_Validate_BorderControl") || is("WC_Validate_MigrationTreaty") ||
        is("WC_Validate_ArmsControlTreaty") || is("WC_Validate_TradeTreaty") || is("WC_Validate_DiploVictory"))
        return MetPlayers(player);
    if (is("WC_Validate_PublicWorks")) {
        return cached(m_cache.projects, [&] {
            Hashes result;
            for (const auto& row : m_game.Projects())
                if (row.spaceRace || row.wmd) result.push_back(row.hash);
            return result;
        });
    }
    if (is("WC_Validate_Patronage")) return Patronage();
    if (is("WC_Validate_DeforestationFeature")) {
        return cached(m_cache.features, [&] {
            return Select(m_game.Features(), {"FEATURE_MARSH", "FEATURE_FOREST", "FEATURE_JUNGLE"});
        });
    }
    if (is("WC_Validate_ESPIONAGE_PACT")) {
        return cached(m_cache.operations, [&] {
            Hashes result;
            for (const auto& row : m_game.UnitOperations())
                if (Is(row.categoryInUI, "OFFENSIVESPY") && row.baseProbability > 0) result.push_back(row.hash);
            return result;
        });
    }
    if (is("WC_Validate_MILITARY_ADVISORY")) {
        return cached(m_cache.promotions, [&] {
            return Select(m_game.UnitPromotionClasses(), {
                "PROMOTION_CLASS_RECON", "PROMOTION_CLASS_MELEE", "PROMOTION_CLASS_RANGED",
                "PROMOTION_CLASS_ANTI_CAVALRY", "PROMOTION_CLASS_LIGHT_CAVALRY",
                "PROMOTION_CLASS_HEAVY_CAVALRY", "PROMOTION_CLASS_SIEGE"});
        });
    }
    return std::nullopt;
}

} // namespace Host::Scripting::WorldCongress
