#pragma once

#include <algorithm>
#include <atomic>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace GameCore::AI {
template<class Site, class Scratch = int, class Plot = int>
struct RegionEvaluator {
    using Evaluate = std::function<bool(const Plot*, Site&, Scratch&)>;
    std::int32_t player = -1;
    std::uint32_t region = UINT32_MAX;
    std::vector<Site> sites;
    Evaluate evaluator;
    Scratch scratch{};
    bool has_location = false, complete = false;

    // Linux XP2 template RegionEvaluator.RegionEvaluator
    RegionEvaluator() = default;
    RegionEvaluator(const RegionEvaluator&) = default;
    RegionEvaluator(RegionEvaluator&&) = default;
    // Linux XP2 template RegionEvaluator.~RegionEvaluator
    virtual ~RegionEvaluator() = default;

    // Resolve the region after storing the supplied callback, as in Initialize.
    // Linux XP2 template RegionEvaluator.Initialize
    void Initialize(std::int32_t owner, std::uint32_t id, const Evaluate& fn, auto plot_count,
                    const std::function<void(Scratch&)>& initialize = {}) {
        player = owner;
        region = id;
        evaluator = fn;
        if (const auto count = plot_count(id)) {
            sites.resize(*count);
            if (initialize) initialize(Scratchpad());
        }
        has_location = complete = false;
    }
    // Linux XP2 template RegionEvaluator.InitializeFromLoad
    void InitializeFromLoad(const Evaluate& fn) { evaluator = fn; }
    // Linux XP2 template RegionEvaluator.Reset
    void Reset() { complete = false; }
    // Linux XP2 template RegionEvaluator.GetRegion
    std::uint32_t GetRegion() const { return region; }
    // Linux XP2 template RegionEvaluator.IsReady
    bool IsReady() const {
        // Military may poll in the same dispatch, before Control joins the workers.
        return std::atomic_ref<const bool>(complete).load(std::memory_order_acquire);
    }
    // Linux XP2 template RegionEvaluator.HasLocation
    bool HasLocation() const { return has_location; }
    // Linux XP2 template RegionEvaluator.Scratchpad
    Scratch& Scratchpad() { return scratch; }
    // Linux XP2 template RegionEvaluator.begin
    auto begin() { return sites.begin(); }
    // Linux XP2 template RegionEvaluator.end
    auto end() { return sites.end(); }
    auto begin() const { return sites.begin(); }
    auto end() const { return sites.end(); }
    // Linux XP2 template RegionEvaluator.back
    Site& back() { return sites.back(); }
    const Site& back() const { return sites.back(); }

    // Linux XP2 template RegionEvaluator.Read
    void Read(auto& in) {
        int version;
        in >> version;
        if (version != 1) throw std::runtime_error("unsupported region evaluator version");
        in >> player >> region >> sites >> scratch >> has_location;
    }
    // Linux XP2 template RegionEvaluator.Write
    void Write(auto& out) const {
        out << 1 << player << region << sites << scratch << has_location;
    }
    // Linux XP2 template RegionEvaluator.toString
    std::string toString(auto format) const {
        return "Player " + std::to_string(player) + ", region " + std::to_string(std::int32_t(region)) +
               ", " + std::to_string(sites.size()) + " evals, " + (has_location ? "has" : "no") +
               " good spot, Evals: " + format(sites) + " Scratchpad: " + format(scratch);
    }

    void Execute(const auto& plots, auto region_of) {
        Scan(sites, has_location, complete, [&](auto accept) {
            if (region == UINT32_MAX || !evaluator) return;
            for (const auto* plot : plots) {
                if (!plot || region_of(*plot) != region) continue;
                if (!accept([&](Site& site) { return evaluator(plot, site, Scratchpad()); })) break;
            }
        });
    }

    static void Scan(std::vector<Site>& sites, bool& found, bool& ready, auto visit) {
        found = false;
        std::ranges::fill(sites, Site{});
        std::size_t filled = 0;
        visit([&](auto evaluate) {
            if (filled == sites.size()) return false;
            found |= evaluate(sites[filled++]);
            return true;
        });
        std::stable_sort(sites.begin(), sites.end());
        std::atomic_ref<bool>(ready).store(true, std::memory_order_release);
    }

    static void Execute(std::int32_t id, std::vector<Site>& sites, bool& has_location, bool& complete,
                        const auto& plots, auto evaluate) {
        Scan(sites, has_location, complete, [&](auto accept) {
            if (id == -1) return;
            Scratch scratch{};
            for (std::int32_t i = 0; i < static_cast<std::int32_t>(plots.size()); ++i) {
                if (plots[i].region != id) continue;
                if (!accept([&](Site& site) { return evaluate(i, site, scratch); })) break;
            }
        });
    }
};
} // namespace GameCore::AI
