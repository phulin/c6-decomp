#include "Host/Scripting/Maps/Resources.hpp"

#include <algorithm>
#include <cmath>

namespace Host::Scripting::Maps {

namespace {

const char* const scoreRoll = "Resource Placement Score Adjust";

using Indices = std::vector<int>;

class ResourceGenerator {
public:
    ResourceGenerator(Script& script, const ResourceArguments& arguments);
    void Run();

private:
    using ScoredPlots = std::vector<Script::ScoredPlot>;

    const Rules::Resource& Row(int resource) const { return rules_.resources[std::size_t(resource)]; }
    bool CanHave(int plot, int resource) const { return game_.CanHaveResource(plot, Row(resource).hash); }
    // The resources of a class which occur on land or at sea.
    Indices OfClass(ResourceClass resourceClass, int Rules::Resource::* frequency) const;
    Indices Others(int Rules::Resource::* frequency) const;

    void Luxuries();
    void PlaceLuxury(int resource, int continent);
    void Strategics();
    void PlaceStrategics(int continent, double weight, const Indices& strategics);
    // Bonus resources over the whole map, on land or at sea.
    void OtherResources(int Rules::Resource::* frequency, double scale);

    // Scores each plot of a continent that can have the resource and keeps
    // those with at most one resource next to them.
    ScoredPlots ScoreContinentPlots(int resource, int continent, double crowding, bool avoidIce);
    void PlaceBest(const ScoredPlots& plots, int resource, double count);

    void WaterResources(ResourceClass resourceClass, const std::vector<Rules::SeaResources>& counts);
    // Places one resource between two latitudes.
    void WaterBand(int resource, double latitudeMax, double latitudeMin, bool luxury);
    bool PlaceWater(int resource, int plot, bool luxury);
    int CoastPlotsAwayFromIce() const;

    void RemoveCrowdedOthers();

    Script& script_;
    Game& game_;
    const Rules& rules_;
    const ResourceArguments arguments_;
    static constexpr int luxuriesPerRegion_ = 4;
    static constexpr double luxuryPercentage_ = 19.33;
    static constexpr double strategicPercentage_ = 21.7;
    static constexpr int standardPercentage_ = 30;
    int targetPercentage_ = standardPercentage_;
    double occurrences_ = 0;
    // The plots found for each strategic. They add up across continents.
    std::vector<int> strategicPlots_;
    // Water resources still to place, and whether an odd number is wanted.
    Indices water_;
    bool odd_ = false;
};

ResourceGenerator::ResourceGenerator(Script& script, const ResourceArguments& arguments)
    : script_(script), game_(script.game), rules_(script.rules), arguments_(arguments),
      strategicPlots_(script.rules.resources.size()) {
    switch (arguments.resources.value_or(0)) {
    case 1: targetPercentage_ += -3; break;
    case 3: targetPercentage_ += 3; break;
    case 4: targetPercentage_ += script.Random(9, "Random Resources - Lua") - 4; break;
    }
}

void ResourceGenerator::Run() {
    Luxuries();
    WaterResources(ResourceClass::Luxury, rules_.seaLuxuries);
    Strategics();
    WaterResources(ResourceClass::Strategic, rules_.seaStrategics);
    OtherResources(&Rules::Resource::frequency, 1);
    OtherResources(&Rules::Resource::seaFrequency, 1.25);
    RemoveCrowdedOthers();
}

Indices ResourceGenerator::OfClass(ResourceClass resourceClass, int Rules::Resource::* frequency) const {
    Indices found;
    for (std::size_t i = 0; i < rules_.resources.size(); ++i)
        if (rules_.resources[i].resourceClass == resourceClass && rules_.resources[i].*frequency > 0)
            found.push_back(int(i));
    return found;
}

bool IsOther(ResourceClass resourceClass) {
    return resourceClass != ResourceClass::Strategic && resourceClass != ResourceClass::Luxury
        && resourceClass != ResourceClass::Artifact;
}

Indices ResourceGenerator::Others(int Rules::Resource::* frequency) const {
    Indices found;
    for (std::size_t i = 0; i < rules_.resources.size(); ++i)
        if (IsOther(rules_.resources[i].resourceClass) && rules_.resources[i].*frequency > 0)
            found.push_back(int(i));
    return found;
}

void ResourceGenerator::Luxuries() {
    Indices luxuries = script_.Shuffled(OfClass(ResourceClass::Luxury, &Rules::Resource::frequency));
    for (const int continent : game_.ContinentsInUse()) {
        double plots = double(game_.ContinentPlots(continent).size());
        if (arguments_.waterLuxuries == 1 && arguments_.startConfiguration != 3) plots = plots / 2;
        occurrences_ = targetPercentage_ / 100.0 * plots * luxuryPercentage_ / 100 / luxuriesPerRegion_;

        // Each placed luxury leaves the list, and the index still moves on.
        int placed = 0;
        int failed = 0;
        std::size_t index = 0;
        while (placed < luxuriesPerRegion_ && failed < 2) {
            // The script finds the entry through the resource table, one-based.
            const bool valid = index < luxuries.size() && index + 1 < rules_.resources.size();
            if (valid) {
                const int resource = luxuries[index];
                luxuries.erase(luxuries.begin() + std::ptrdiff_t(index));
                PlaceLuxury(resource, continent);
                ++index;
                ++placed;
                failed = 0;
            }
            if (index + 1 > luxuries.size()) {
                index = 0;
                ++failed;
            } else if (!valid) {
                ++failed;
            }
        }
    }
}

void ResourceGenerator::PlaceLuxury(int resource, int continent) {
    const ScoredPlots plots = ScoreContinentPlots(resource, continent, 3.75, true);
    PlaceBest(plots, resource, occurrences_ > 1 ? occurrences_ : 1);
}

ResourceGenerator::ScoredPlots ResourceGenerator::ScoreContinentPlots(
    int resource, int continent, double crowding, bool avoidIce) {
    ScoredPlots plots;
    for (const int plot : game_.ContinentPlots(continent)) {
        if ((avoidIce && script_.IsAdjacentToIce(plot)) || !CanHave(plot, resource)) continue;
        const int adjacent = game_.AdjacentResourceCount(plot);
        const double score = 500 / ((adjacent + 1) * crowding) + script_.Random(100, scoreRoll);
        if (adjacent <= 1) plots.push_back({plot, score});
    }
    Script::SortByScore(plots);
    return plots;
}

void ResourceGenerator::PlaceBest(const ScoredPlots& plots, int resource, double count) {
    for (std::size_t i = 0; double(i + 1) <= count && i < plots.size(); ++i)
        game_.SetResource(plots[i].plot, Row(resource).hash, 1);
}

void ResourceGenerator::Strategics() {
    const Indices continents = game_.ContinentsInUse();
    Indices strategics = OfClass(ResourceClass::Strategic, &Rules::Resource::frequency);

    // How rich each continent is.
    std::vector<double> weights;
    for (const auto& row : rules_.distributions) {
        if (row.continents != int(continents.size())) continue;
        const auto add = [&weights](int count, double weight) {
            if (count > 0) weights.insert(weights.end(), std::size_t(count), weight);
        };
        if (arguments_.startConfiguration == 1) {
            add(row.continents, 1);
        } else {
            add(row.scarce, 1 - row.percentAdjusted / 100.0);
            add(row.average, 1);
            add(row.plentiful, 1 + row.percentAdjusted / 100.0);
        }
    }
    weights = script_.Shuffled(std::move(weights));

    for (std::size_t i = 0; i < continents.size(); ++i) {
        strategics = script_.Shuffled(std::move(strategics));
        PlaceStrategics(continents[i], i < weights.size() ? weights[i] : 0, strategics);
    }
}

void ResourceGenerator::PlaceStrategics(int continent, double weight, const Indices& strategics) {
    const Indices continentPlots = game_.ContinentPlots(continent);
    int totalFrequency = 0;
    for (const int resource : strategics) {
        totalFrequency += Row(resource).frequency;
        for (const int plot : continentPlots)
            if (CanHave(plot, resource)) ++strategicPlots_[std::size_t(resource)];
    }

    struct Order {
        int resource;
        int plots;
    };
    std::vector<Order> order;
    for (std::size_t i = 0; i < strategics.size(); ++i) {
        // The count is read by position in the list, not by resource.
        order.push_back({strategics[i], i + 1 < strategicPlots_.size() ? strategicPlots_[i + 1] : 0});
    }
    Sort(order, [](const Order& a, const Order& b) { return a.plots < b.plots; });

    occurrences_ = double(continentPlots.size()) * (targetPercentage_ / 100.0) * (strategicPercentage_ / 100);
    const int crowding = 15 + (standardPercentage_ < targetPercentage_ ? 5
                               : standardPercentage_ > targetPercentage_ ? -5 : 0);
    for (const Order& row : order) {
        const int frequency = Row(row.resource).frequency;
        double count = occurrences_ * (double(frequency) / totalFrequency) * weight;
        if (frequency > 1 && count < 1) count = 1;
        const ScoredPlots plots = ScoreContinentPlots(row.resource, continent, crowding, false);
        // The next continent adds to the plots kept here.
        strategicPlots_[std::size_t(row.resource)] = int(plots.size());
        PlaceBest(plots, row.resource, count);
    }
}

void ResourceGenerator::OtherResources(int Rules::Resource::* frequency, double scale) {
    const Indices others = script_.Shuffled(Others(frequency));
    int validPlots = 0;
    std::vector<int> plotCounts(rules_.resources.size());
    for (int plot = 0; plot < script_.PlotCount(); ++plot) {
        bool valid = false;
        for (const int resource : others) {
            if (!CanHave(plot, resource)) continue;
            ++plotCounts[std::size_t(resource)];
            valid = true;
        }
        if (valid) ++validPlots;
    }

    struct Order {
        int resource;
        int plots;
    };
    std::vector<Order> order;
    int totalFrequency = 0;
    for (std::size_t i = 0; i < others.size(); ++i) {
        // Again by position in the list.
        order.push_back({others[i], i + 1 < plotCounts.size() ? plotCounts[i + 1] : 0});
        totalFrequency += Row(others[i]).*frequency;
    }
    Sort(order, [](const Order& a, const Order& b) { return a.plots < b.plots; });

    occurrences_ = targetPercentage_ / 100.0 * validPlots * (100 - strategicPercentage_ - luxuryPercentage_)
        / 100 / totalFrequency * scale;
    for (const Order& row : order) {
        ScoredPlots plots;
        for (int x = 0; x < rules_.width; ++x) {
            for (int y = 0; y < rules_.height; ++y) {
                const int plot = script_.Index(x, y);
                if (!CanHave(plot, row.resource)) continue;
                const double score = 500 / ((game_.AdjacentResourceCount(plot) + 1) * 1.1);
                plots.push_back({plot, score + script_.Random(100, scoreRoll)});
            }
        }
        Script::SortByScore(plots);
        PlaceBest(plots, row.resource, occurrences_ * (Row(row.resource).*frequency));
    }
}

int ResourceGenerator::CoastPlotsAwayFromIce() const {
    int count = 0;
    for (int plot = 0; plot < script_.PlotCount(); ++plot)
        if (game_.Get(plot, Value::Terrain) == script_.terrain.coast && !script_.IsAdjacentToIce(plot)) ++count;
    return count;
}

void ResourceGenerator::WaterResources(ResourceClass resourceClass,
                                       const std::vector<Rules::SeaResources>& counts) {
    const bool luxury = resourceClass == ResourceClass::Luxury;
    water_ = script_.Shuffled(OfClass(resourceClass, &Rules::Resource::seaFrequency));

    int wanted = 0;
    const int size = std::min(std::max(rules_.mapSize, 0), 5);
    for (const auto& row : counts)
        if (row.mapArgument == arguments_.waterLuxuries) wanted = row.count[size];
    if (wanted == 0) return;
    odd_ = wanted % 2 == 1;
    const int resources = (wanted + 1) / 2;

    const int plots = CoastPlotsAwayFromIce();
    occurrences_ = targetPercentage_ / 100.0 * plots * (luxury ? luxuryPercentage_ : strategicPercentage_)
        / 100 / resources / (luxury ? 2 : 12);

    // Cold waters, then warm. Placing a resource can shorten the list that
    // these loops index.
    for (const bool warm : {false, true}) {
        for (int i = 0; i < resources; ++i) {
            if (std::size_t(i) >= water_.size()) return;
            WaterBand(water_[std::size_t(i)], warm ? 35.0 : 100.0, warm ? 0.0 : 35.1, luxury);
        }
    }
}

void ResourceGenerator::WaterBand(int resource, double latitudeMax, double latitudeMin, bool luxury) {
    const double count = luxury ? occurrences_ * Row(resource).seaFrequency : occurrences_;
    const double half = rules_.height / 2.0;
    bool endOdd = false;
    bool first = true;
    int placed = 0;
    for (int x = 0; x < rules_.width; ++x) {
        for (int y = 0; y < rules_.height; ++y) {
            const int plot = script_.Index(x, y);
            const double latitude = std::abs(half - y) / half * 100.0;
            if (game_.Is(plot, Is::Water) && !script_.IsAdjacentToIce(plot)
                && latitude < latitudeMax && latitude > latitudeMin && placed <= count
                && PlaceWater(resource, plot, luxury)) {
                if (first) {
                    if (odd_) {
                        endOdd = true;
                    } else {
                        if (water_.empty()) return;
                        water_.erase(water_.begin());
                    }
                    first = false;
                }
                ++placed;
            }
            if (endOdd) odd_ = false;
        }
    }
}

bool ResourceGenerator::PlaceWater(int resource, int plot, bool luxury) {
    if (!CanHave(plot, resource)) return false;
    double crowding = 3.0;
    if (standardPercentage_ < targetPercentage_) crowding += -1.5;
    else if (standardPercentage_ > targetPercentage_) crowding += luxury ? 1 : -0.5;
    double score = script_.Random(15 * occurrences_ + 300, scoreRoll);
    score = score / ((game_.AdjacentResourceCount(plot) + 1) * crowding);
    if (luxury) score = score * Row(resource).seaFrequency;
    if (score < 85 + 5 * occurrences_) return false;
    game_.SetResource(plot, Row(resource).hash, 1);
    return true;
}

void ResourceGenerator::RemoveCrowdedOthers() {
    for (int x = 0; x < rules_.width; ++x) {
        for (int y = 0; y < rules_.height; ++y) {
            const int plot = script_.Index(x, y);
            if (game_.Get(plot, Value::ResourceCount) <= 0) continue;
            for (const auto& row : rules_.resources) {
                if (!IsOther(row.resourceClass) || row.hash != game_.Get(plot, Value::ResourceHash)) continue;
                int matches = 0;
                for (int direction = 0; direction < DirectionCount; ++direction) {
                    const int adjacent = script_.Adjacent(plot, direction);
                    if (adjacent != None && game_.Get(adjacent, Value::ResourceCount) > 0
                        && game_.Get(adjacent, Value::ResourceHash) == row.hash)
                        ++matches;
                }
                if (matches >= 2) game_.RemoveResource(plot);
            }
        }
    }
}

} // namespace

void PlaceResources(Script& script, const ResourceArguments& arguments) {
    ResourceGenerator(script, arguments).Run();
}

} // namespace Host::Scripting::Maps
