#include "Host/Scripting/Maps/StartingPlots.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace Host::Scripting::Maps {

namespace {

constexpr int balanced = 1;
constexpr int legendary = 3;

using Plots = std::vector<int>;
using Biases = std::vector<Rules::StartBias>;

// The starts still open to one civ. Removing one leaves a gap, because the
// script can be walking the list at the time. None is a gap.
class Candidates {
public:
    Candidates() = default;
    explicit Candidates(Plots plots) : plots_(std::move(plots)) {}

    std::size_t Slots() const { return plots_.size(); }
    int At(std::size_t slot) const { return plots_[slot]; }
    int Size() const { return int(plots_.size() - std::size_t(std::count(plots_.begin(), plots_.end(), None))); }
    // The first one in pairs() order, or None.
    int First() const {
        for (const int plot : plots_)
            if (plot != None) return plot;
        return None;
    }
    Plots All() const {
        Plots all;
        for (const int plot : plots_)
            if (plot != None) all.push_back(plot);
        return all;
    }
    // Returns whether the plot was present. The last copy goes.
    bool Remove(int plot) {
        const auto found = std::find(plots_.rbegin(), plots_.rend(), plot);
        if (found == plots_.rend()) return false;
        *found = None;
        return true;
    }
    // Leaves the other slots as gaps.
    void KeepOnly(int plot) {
        for (int& other : plots_)
            if (other != plot) other = None;
    }
    void Assign(Plots plots) { plots_ = std::move(plots); }

private:
    Plots plots_;
};

class StartingPlots {
public:
    StartingPlots(Script& script, const StartArguments& arguments)
        : script_(script), game_(script.game), rules_(script.rules), arguments_(arguments) {}

    void Run();

private:
    // Calls visit(plot) for each plot from -range to last, by column.
    // Stops and returns true when visit does.
    template<class Visit>
    bool AnyAround(int plot, int range, int last, Visit visit) const {
        for (int dx = -range; dx <= last; ++dx) {
            for (int dy = -range; dy <= last; ++dy) {
                const int other = game_.PlotXY(script_.X(plot), script_.Y(plot), dx, dy);
                if (other != None && visit(other)) return true;
            }
        }
        return false;
    }
    template<class Visit>
    bool AnyWithin(int plot, int range, Visit visit) const {
        return AnyAround(plot, range, range, visit);
    }

    bool HasResource(int plot) const { return game_.Get(plot, Value::ResourceCount) > 0; }
    bool HasClass(int plot, ResourceClass resourceClass) const;
    // Places one of the resource on the first plot around that can have it.
    bool PlaceAround(int plot, int range, int resourceHash);

    int MajorStart(int region);
    int MinorStart(int region);
    template<class Checks>
    int BestStart(std::vector<Script::ScoredPlot> plots, Checks checks);
    bool HasWater(int plot) const { return game_.Is(plot, Is::FreshWater) || game_.Is(plot, Is::CoastalLand); }
    bool HasValidAdjacent(int plot, int minor) const;
    bool AwayFromNaturalWonders(int plot, bool minor) const;
    bool AwayFrom(int plot, const Plots& starts, int distance) const;
    void RemoveBonusHere(int plot);

    void AddBonusFoodProduction(int plot);
    void AddTagged(int plot, const std::vector<int>& bonus);
    void AddLeyLine(int plot);
    void AddResourcesBalanced();
    void AddResourcesLegendary();
    void BalancedStrategic(int plot);
    bool AddLuxury(int plot);
    bool AddBonus(int plot);
    bool IsContinentalDivide(int plot) const;
    void RemoveResourceNearby(int plot);

    // Start biases. A civ is its position in candidates_, majors first.
    void ApplyStartBiases(bool minor);
    int PlayerOf(int civ) const {
        return civ < majorCount_ ? majors_[std::size_t(civ)] : minors_[std::size_t(civ - majorCount_)];
    }
    std::vector<int> BiasTargets(const Biases& biases, int civ, int tier) const;
    // Narrows a civ's candidates to those a bias likes, if there are any.
    void ApplyBias(const Plots& liked, int civ, bool minor);
    void ApplyResourceBias(int civ, int tier, bool minor);
    void ApplyCountedBias(const Biases& biases, Value value, int civ, int tier, bool minor);
    void ApplyRiverBias(int civ, bool minor);
    void RemoveFromOthers(int plot, bool minor, int civ);
    void RestoreStarts(bool minor, Plots spare);

    Script& script_;
    Game& game_;
    const Rules& rules_;
    const StartArguments arguments_;
    int defaultMajors_ = 0;
    int majorCount_ = 0;
    int minorCount_ = 0;
    std::vector<int> majors_, waterMajors_, minors_;
    Plots majorStarts_, minorStarts_;
    std::vector<Candidates> candidates_;
};

void StartingPlots::Run() {
    defaultMajors_ = 8;
    if (rules_.mapSize >= 0 && std::size_t(rules_.mapSize) < rules_.maps.size())
        defaultMajors_ = rules_.maps[std::size_t(rules_.mapSize)].defaultPlayers;

    const std::vector<int> alive = game_.AliveMajors();
    for (const int player : alive) (game_.StartsInOcean(player) ? waterMajors_ : majors_).push_back(player);
    // Without enough ocean for all of them, everyone starts on land. The
    // ocean starts are still placed at the end.
    if (game_.OceanStartCandidates(false) < 8 * int(waterMajors_.size())) majors_ = alive;
    majorCount_ = int(majors_.size());
    minors_ = game_.AliveMinors();
    minorCount_ = int(minors_.size());

    game_.DivideIntoMajorRegions(majorCount_, arguments_.majorFertility, arguments_.minorFertility, false);
    for (int region = majorCount_ - 1; region >= 0; --region) {
        const int start = MajorStart(region);
        if (start == None) continue;
        game_.MarkMajorRegionUsed(region);
        majorStarts_.push_back(start);
    }
    ApplyStartBiases(false);

    if (arguments_.startConfiguration == balanced) AddResourcesBalanced();
    else if (arguments_.startConfiguration == legendary) AddResourcesLegendary();

    Plots landStarts;
    for (int civ = 0; civ < majorCount_; ++civ) {
        const int start = candidates_[std::size_t(civ)].First();
        if (start == None) continue;
        AddLeyLine(start);
        game_.SetStartingPlot(PlayerOf(civ), start);
        landStarts.push_back(start);
    }

    game_.DivideIntoMinorRegions(minorCount_);
    const int regions = game_.MinorStartCount();
    for (int region = 0; region < regions && int(minorStarts_.size()) < minorCount_; ++region) {
        const int start = MinorStart(region);
        if (start != None) minorStarts_.push_back(start);
    }
    ApplyStartBiases(true);
    for (int civ = majorCount_; civ < majorCount_ + minorCount_; ++civ) {
        const int start = candidates_[std::size_t(civ)].First();
        if (start != None) game_.SetStartingPlot(PlayerOf(civ), start);
    }

    if (waterMajors_.empty()) return;
    const int placed = game_.PlaceOceanStarts(false, int(waterMajors_.size()), landStarts);
    for (int i = 0; i < placed; ++i)
        game_.SetStartingPlot(waterMajors_[std::size_t(i)], game_.OceanStartPlot(i));
}

// The first plot by fertility to pass every check, or failing that, the
// first to pass the most. None without plots.
template<class Checks>
int StartingPlots::BestStart(std::vector<Script::ScoredPlot> plots, Checks checks) {
    if (plots.empty()) return None;
    Script::SortByScore(plots);
    int fallback = plots.front().plot;
    int fallbackScore = -1;
    for (const auto& row : plots) {
        // checks returns the number of checks passed, or None for all of them.
        const int passed = checks(row.plot);
        if (passed == None) {
            RemoveBonusHere(row.plot);
            return row.plot;
        }
        if (passed - 1 > fallbackScore) {
            fallback = row.plot;
            fallbackScore = passed - 1;
        }
    }
    return fallback;
}

int StartingPlots::MajorStart(int region) {
    const auto plots = game_.MajorStartPlots(region);
    if (!plots) return None;
    std::vector<Script::ScoredPlot> scored;
    for (const int plot : *plots) scored.push_back({plot, double(game_.Fertility(plot, region, true))});

    const auto& p = rules_.parameters;
    const int defaultMinors = defaultMajors_ * 3 / 2;
    const bool checkLuxuries = std::ceil(defaultMajors_ * 1.25) + defaultMinors > minorCount_ + majorCount_;
    bool found = false;
    const int start = BestStart(std::move(scored), [&](int plot) {
        if (game_.Is(plot, Is::Impassable)) return 0;
        if (game_.Is(plot, Is::Water)) return 1;
        if (!AwayFrom(plot, majorStarts_, p.majorDistance - p.majorDistanceRange)) return 2;
        const bool hasLuxury = !checkLuxuries || AnyWithin(plot, 2, [this](int other) {
            return HasResource(other) && HasClass(other, ResourceClass::Luxury);
        });
        if (!hasLuxury) return 3;
        // Without the luxury check this plot has not earned its score.
        const int skipped = checkLuxuries ? 4 : 3;
        if (!HasWater(plot)) return skipped;
        if (!HasValidAdjacent(plot, 0)) return 5;
        if (!AwayFromNaturalWonders(plot, false)) return 6;
        if (HasResource(plot) && !HasClass(plot, ResourceClass::Bonus)) return 7;
        if (game_.Get(plot, Value::Feature) == script_.feature.oasis) return 8;
        found = true;
        return None;
    });
    if (found) AddBonusFoodProduction(start);
    return start;
}

int StartingPlots::MinorStart(int region) {
    const auto plots = game_.MinorStartPlots(region);
    if (!plots) return None;
    std::vector<Script::ScoredPlot> scored;
    for (const int plot : *plots) scored.push_back({plot, double(game_.Fertility(plot, None, false))});

    return BestStart(std::move(scored), [&](int plot) {
        if (game_.Is(plot, Is::Impassable)) return 0;
        if (game_.Is(plot, Is::Water)) return 1;
        if (!AwayFrom(plot, majorStarts_, rules_.parameters.minorMajorDistance)) return 2;
        if (!AwayFrom(plot, minorStarts_, rules_.parameters.minorDistance)) return 3;
        if (!HasValidAdjacent(plot, 2)) return 4;
        if (!AwayFromNaturalWonders(plot, true)) return 5;
        if (HasResource(plot) && !HasClass(plot, ResourceClass::Bonus)) return 6;
        if (game_.Get(plot, Value::Feature) == script_.feature.oasis) return 7;
        return None;
    });
}

bool StartingPlots::HasValidAdjacent(int plot, int minor) const {
    const Terrains& t = script_.terrain;
    const auto isSnow = [&t](int terrain) { return terrain == t.snow || terrain == t.snowHills; };
    const auto isDesert = [&t](int terrain) { return terrain == t.desert || terrain == t.desertHills; };

    int impassable = 0;
    int water = 0;
    int snow = isSnow(game_.Get(plot, Value::Terrain));
    int desert = isDesert(game_.Get(plot, Value::Terrain));

    int north = 0;
    int south = 0;
    if (minor == 0) {
        north = int(std::ceil(rules_.height * arguments_.maxY / 100.0));
        south = int(std::ceil(rules_.height * arguments_.minY / 100.0));
    }
    const int y = script_.Y(plot);
    if (y <= south || y > rules_.height - north || (north == 0 && south == 0 && minor == 0)) return false;

    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script_.Adjacent(plot, direction);
        if (adjacent == None) continue;
        const int terrain = game_.Get(adjacent, Value::Terrain);
        impassable += game_.Is(adjacent, Is::Impassable);
        water += game_.Is(adjacent, Is::Water);
        snow += isSnow(terrain);
        desert += isDesert(terrain);
    }

    const int stricter = arguments_.startConfiguration == balanced && minor == 0 ? 1 : 0;
    if (impassable >= 2 + minor - stricter || (arguments_.land && impassable >= 2 + minor)) return false;
    if (water + impassable >= 4 + minor - stricter) return false;
    if (water >= 3 + minor - stricter) return false;
    if (minor == 0 && (desert > 2 - stricter || snow > 1 - stricter)) return false;
    return minor == 0 || snow <= 2;
}

bool StartingPlots::AwayFromNaturalWonders(int plot, bool minor) const {
    if (arguments_.startConfiguration == legendary) return true;
    const int distance = minor ? rules_.parameters.minorNaturalWonderDistance
                               : rules_.parameters.majorNaturalWonderDistance;
    return !AnyWithin(plot, distance, [this](int other) { return game_.Is(other, Is::NaturalWonder); });
}

bool StartingPlots::AwayFrom(int plot, const Plots& starts, int distance) const {
    return std::none_of(starts.begin(), starts.end(),
                        [&](int start) { return game_.Distance(plot, start) <= distance; });
}

bool StartingPlots::HasClass(int plot, ResourceClass resourceClass) const {
    const int resource = game_.Get(plot, Value::Resource);
    return resource >= 0 && std::size_t(resource) < rules_.resources.size()
        && rules_.resources[std::size_t(resource)].resourceClass == resourceClass;
}

void StartingPlots::RemoveBonusHere(int plot) {
    if (HasClass(plot, ResourceClass::Bonus)) game_.RemoveResource(plot);
}

bool StartingPlots::PlaceAround(int plot, int range, int resourceHash) {
    return AnyWithin(plot, range, [&](int other) {
        if (!game_.CanHaveResource(other, resourceHash) || other == plot) return false;
        game_.SetResource(other, resourceHash, 1);
        return true;
    });
}

void StartingPlots::AddBonusFoodProduction(int plot) {
    int food = 0;
    int production = 0;
    int maxFood = 0;
    int maxProduction = 0;
    for (int direction = 0; direction < DirectionCount; ++direction) {
        const int adjacent = script_.Adjacent(plot, direction);
        if (adjacent == None) continue;
        const int plotFood = game_.Get(adjacent, Value::Food);
        const int plotProduction = game_.Get(adjacent, Value::Production);
        food += plotFood;
        production += plotProduction;
        maxFood = std::max(maxFood, plotFood);
        maxProduction = std::max(maxProduction, plotProduction);
    }
    if (food < 7 || maxFood < 3) {
        // __AddFood compares a row's Index with a Hash, so it finds nothing
        // to add. It still draws a direction.
        AddTagged(plot, {});
    }
    if (production < 5 || maxProduction < 2) {
        std::vector<int> bonus;
        for (const auto& row : rules_.resources)
            if (row.resourceClass == ResourceClass::Bonus)
                bonus.insert(bonus.end(), std::size_t(row.productionTags), row.hash);
        AddTagged(plot, bonus);
    }
}

void StartingPlots::AddTagged(int plot, const std::vector<int>& bonus) {
    int direction = script_.Random(DirectionCount, "Random Direction");
    for (int i = 0; i < DirectionCount; ++i) {
        const int adjacent = script_.Adjacent(plot, direction);
        if (adjacent != None) {
            for (const int resource : script_.Shuffled(bonus)) {
                if (!game_.CanHaveResource(adjacent, resource)) continue;
                game_.SetResource(adjacent, resource, 1);
                return;
            }
        }
        direction = (direction + 1) % DirectionCount;
    }
}

void StartingPlots::AddLeyLine(int plot) {
    std::vector<int> leyLines;
    for (const auto& row : rules_.resources)
        if (row.resourceClass == ResourceClass::LeyLine) leyLines.push_back(row.hash);
    for (const int resource : script_.Shuffled(leyLines))
        if (PlaceAround(plot, 2, resource)) return;
}

void StartingPlots::AddResourcesBalanced() {
    const auto& p = rules_.parameters;
    for (const int plot : majorStarts_) {
        RemoveResourceNearby(plot);
        BalancedStrategic(plot);
    }
    for (const int plot : majorStarts_) {
        // The script finds the highest fertility of any start and never uses it.
        int fertility = game_.Fertility(plot, None, false);
        if (fertility <= 0) continue;
        if (IsContinentalDivide(plot)) {
            fertility -= p.continentalDivideWeight;
        } else {
            while (fertility >= p.luxuryWeight && AddLuxury(plot)) fertility -= p.luxuryWeight;
        }
        while (fertility >= p.bonusWeight && AddBonus(plot)) fertility -= p.bonusWeight;
    }
}

void StartingPlots::AddResourcesLegendary() {
    // What one start leaves carries over to the next.
    int bonus = rules_.parameters.legendaryBonus;
    int luxuries = rules_.parameters.legendaryLuxury;
    for (const int plot : majorStarts_) {
        BalancedStrategic(plot);
        if (IsContinentalDivide(plot)) {
            --luxuries;
        } else {
            while (luxuries > 0 && AddLuxury(plot)) --luxuries;
        }
        bonus += 2 * luxuries;
        while (bonus > 0 && AddBonus(plot)) --bonus;
    }
}

void StartingPlots::BalancedStrategic(int plot) {
    const int era = rules_.startEra.value_or(1);
    for (const auto& row : rules_.resources) {
        if (row.resourceClass != ResourceClass::Strategic || row.revealedEra < era - 1 || row.revealedEra > era + 1)
            continue;
        // __FindSpecificStrategic compares the hash with a resource index.
        const bool found = AnyWithin(plot, 3, [&](int other) {
            return HasResource(other) && game_.Get(other, Value::Resource) == row.hash;
        });
        if (!found && !PlaceAround(plot, 2, row.hash)) PlaceAround(plot, 3, row.hash);
    }
}

bool StartingPlots::AddLuxury(int plot) {
    // This also compares an index with a hash, so the list stays empty.
    std::vector<int> luxuries;
    AnyWithin(plot, 4, [&](int other) {
        if (HasResource(other))
            for (const auto& row : rules_.resources)
                if (row.resourceClass == ResourceClass::Luxury && row.hash == game_.Get(other, Value::Resource))
                    luxuries.push_back(row.hash);
        return false;
    });
    return AnyWithin(plot, 2, [&](int other) {
        luxuries = script_.Shuffled(std::move(luxuries));
        for (const int resource : luxuries) {
            if (!game_.CanHaveResource(other, resource) || other == plot) continue;
            game_.SetResource(other, resource, 1);
            return true;
        }
        return false;
    });
}

bool StartingPlots::AddBonus(int plot) {
    // Each bonus resource is listed once for every tag of any resource.
    std::vector<int> bonus;
    for (const auto& row : rules_.resources)
        if (row.resourceClass == ResourceClass::Bonus)
            bonus.insert(bonus.end(), std::size_t(rules_.resourceTags), row.hash);
    for (const int resource : script_.Shuffled(std::move(bonus)))
        if (PlaceAround(plot, 2, resource)) return true;
    return false;
}

bool StartingPlots::IsContinentalDivide(int plot) const {
    // Water has no continent, which counts as one here.
    std::optional<int> first;
    return AnyWithin(plot, 4, [&](int other) {
        const int continent = game_.Get(other, Value::Continent);
        if (!first) first = continent;
        return *first != continent;
    });
}

void StartingPlots::RemoveResourceNearby(int plot) {
    // Any class of resource goes, but only one. The game's ipairs starts at
    // index 0 when a table has one, so the first row counts too.
    for (const auto& row : rules_.resources) {
        const int hash = row.hash;
        const bool removed = AnyWithin(plot, 3, [&](int other) {
            if (game_.Get(other, Value::ResourceHash) != hash) return false;
            game_.RemoveResource(other);
            return true;
        });
        if (removed) return;
    }
}

void StartingPlots::ApplyStartBiases(bool minor) {
    const int first = minor ? majorCount_ : 0;
    const int count = minor ? minorCount_ : majorCount_;
    const Plots& starts = minor ? minorStarts_ : majorStarts_;
    candidates_.assign(std::size_t(first + count), Candidates());
    for (int civ = first; civ < first + count; ++civ) candidates_[std::size_t(civ)] = Candidates(starts);

    const Biases* const tables[] = {
        &rules_.resourceBiases, &rules_.featureBiases, &rules_.terrainBiases, &rules_.riverBiases};
    int lastTier = 0;
    for (const Biases* table : tables)
        for (const auto& row : *table) lastTier = std::max(lastTier, row.tier);

    for (int tier = 1; tier <= lastTier; ++tier) {
        // A civ appears once for each of its biases in this tier.
        std::vector<int> civs;
        for (int civ = first; civ < first + count; ++civ)
            for (const Biases* table : tables)
                civs.insert(civs.end(), BiasTargets(*table, civ, tier).size(), civ);
        civs = script_.Shuffled(std::move(civs));

        for (const int civ : civs) {
            if (!BiasTargets(rules_.resourceBiases, civ, tier).empty()) ApplyResourceBias(civ, tier, minor);
            if (!BiasTargets(rules_.featureBiases, civ, tier).empty())
                ApplyCountedBias(rules_.featureBiases, Value::Feature, civ, tier, minor);
            if (!BiasTargets(rules_.terrainBiases, civ, tier).empty())
                ApplyCountedBias(rules_.terrainBiases, Value::Terrain, civ, tier, minor);
            if (!BiasTargets(rules_.riverBiases, civ, tier).empty()) ApplyRiverBias(civ, minor);
        }

        if (tier == lastTier) {
            // Every candidate left leaves the other lists, not only the first.
            for (int civ = first; civ < first + count; ++civ) {
                const Candidates& own = candidates_[std::size_t(civ)];
                if (own.Size() <= 1) continue;
                for (std::size_t slot = 0; slot < own.Slots(); ++slot)
                    if (own.At(slot) != None) RemoveFromOthers(own.At(slot), minor, civ);
            }
        } else {
            for (const int civ : civs)
                if (candidates_[std::size_t(civ)].Size() > 1)
                    RemoveFromOthers(candidates_[std::size_t(civ)].First(), minor, civ);
        }
    }
    RestoreStarts(minor, starts);
}

std::vector<int> StartingPlots::BiasTargets(const Biases& biases, int civ, int tier) const {
    const std::string civilization = game_.Civilization(PlayerOf(civ));
    std::vector<int> targets;
    for (const auto& row : biases)
        if (row.tier == tier && row.civilization == civilization) targets.push_back(row.target);
    return targets;
}

void StartingPlots::ApplyBias(const Plots& liked, int civ, bool minor) {
    Candidates& own = candidates_[std::size_t(civ)];
    if (liked.size() > 1) {
        own.Assign(liked);
    } else if (liked.size() == 1) {
        own.KeepOnly(liked.front());
        RemoveFromOthers(liked.front(), minor, civ);
    }
}

void StartingPlots::ApplyResourceBias(int civ, int tier, bool minor) {
    const std::vector<int> targets = BiasTargets(rules_.resourceBiases, civ, tier);
    Plots liked;
    for (const int plot : candidates_[std::size_t(civ)].All()) {
        const bool likes = AnyWithin(plot, minor ? 1 : 2, [&](int other) {
            return HasResource(other)
                && std::count(targets.begin(), targets.end(), game_.Get(other, Value::Resource)) > 0;
        });
        if (likes) liked.push_back(plot);
    }
    ApplyBias(liked, civ, minor);
}

// Features and terrains: the candidates with the most matching plots nearby
// come first.
void StartingPlots::ApplyCountedBias(const Biases& biases, Value value, int civ, int tier, bool minor) {
    const std::vector<int> targets = BiasTargets(biases, civ, tier);
    const int range = minor ? 2 : 3;
    // The upper bounds exclude the range itself.
    const auto matches = [&](int plot, bool countOwn) {
        int count = 0;
        AnyAround(plot, range, range - 1, [&](int other) {
            if (countOwn || other != plot)
                count += int(std::count(targets.begin(), targets.end(), game_.Get(other, value)));
            return false;
        });
        return count;
    };
    // The plot itself counts for whether a feature matches but not for how
    // much, and the other way around for terrain.
    const bool terrain = value == Value::Terrain;
    std::vector<std::pair<int, int>> liked;
    for (const int plot : candidates_[std::size_t(civ)].All())
        if (matches(plot, !terrain) > 0) liked.emplace_back(plot, matches(plot, terrain));
    std::stable_sort(liked.begin(), liked.end(),
                     [](const auto& a, const auto& b) { return a.second > b.second; });
    Plots plots;
    for (const auto& row : liked) plots.push_back(row.first);
    ApplyBias(plots, civ, minor);
}

void StartingPlots::ApplyRiverBias(int civ, bool minor) {
    const auto withRiver = [&](int range) {
        Plots liked;
        for (const int plot : candidates_[std::size_t(civ)].All())
            if (AnyAround(plot, range, range - 1, [this](int other) { return game_.Is(other, Is::River); }))
                liked.push_back(plot);
        return liked;
    };
    Plots liked = withRiver(1);
    // Majors look further away.
    if (liked.empty() && !minor) liked = withRiver(3);
    ApplyBias(liked, civ, minor);
}

// Takes a start from every other civ. A civ left with one start takes that
// from the others in turn.
void StartingPlots::RemoveFromOthers(int plot, bool minor, int civ) {
    const int first = minor ? majorCount_ : 0;
    const int count = minor ? minorCount_ : majorCount_;
    for (int other = first; other < first + count; ++other) {
        if (other == civ) continue;
        Candidates& candidates = candidates_[std::size_t(other)];
        if (candidates.Remove(plot) && candidates.Size() == 1)
            RemoveFromOthers(candidates.First(), minor, other);
    }
}

// Gives a start nobody holds to each civ left without one.
void StartingPlots::RestoreStarts(bool minor, Plots spare) {
    const int first = minor ? majorCount_ : 0;
    const int count = minor ? minorCount_ : majorCount_;
    for (int civ = first; civ < first + count; ++civ) {
        for (const int plot : candidates_[std::size_t(civ)].All()) {
            const auto found = std::find(spare.begin(), spare.end(), plot);
            if (found == spare.end()) continue;
            spare.erase(found);
            break;
        }
    }
    for (int civ = first; civ < first + count; ++civ) {
        Candidates& own = candidates_[std::size_t(civ)];
        if (own.Size() > 0 || spare.empty()) continue;
        own.Assign({spare.front()});
        spare.erase(spare.begin());
    }
}

} // namespace

void AssignStartingPlots(Script& script, const StartArguments& arguments) {
    StartingPlots(script, arguments).Run();
}

} // namespace Host::Scripting::Maps
