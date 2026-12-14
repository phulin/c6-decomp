#pragma once

#include "c6/clan_entry.hpp"

namespace c6::harvest { struct World; }
namespace c6::unit_lifetime { struct Manager; }

namespace c6::initialization {
[[nodiscard]] std::int32_t GetUnitCount(const StartingGrants&, const Map::Plot&);
}

namespace c6::player_operations {

// Bind these managers to the same builder world, unit roster and player IDs.
// Signals are synchronous. Keep the actor, tribe and returned unit alive.
struct ClanActions {
    using Unit = initialization::StartingUnit;
    ClanOperations& rules;
    const harvest::World& cities;
    unit_lifetime::Manager& lifetime;
    const diplomacy::DiplomaticRelations& relations;
    std::function<bool(Id)> is_ai{};
    std::function<Hash(const Unit&)> controller{};
    std::function<void(Unit&)> processed{}, unit_signal{};
    std::function<void(Id player, std::span<const Hash>)> ai_unit_captured{};
    // Last argument is the target player for incite and unit type for ransom.
    std::function<void(Hash, PlotCoord, Id tribe, Id player, Id)> report{};

    void Bind(Factories&);
};

struct HireClan final : BaseHandler {
    ClanActions& actions;
    explicit HireClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    bool CanStart(bool preview, Parameters*) const override;
    [[nodiscard]] const Map::Plot* FindSpawnPlot(const BarbarianTribe&, const initialization::StartingUnit*) const;
    void Start() override;

};

struct InciteClan final : BaseHandler {
    ClanActions& actions;
    explicit InciteClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    [[nodiscard]] Id GetAgainstPlayer(const BarbarianTribe&) const;
    bool CanStart(bool preview, Parameters*) const override;
    void Start() override;

};

struct RansomClan final : BaseHandler {
    ClanActions& actions;
    explicit RansomClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    bool CanStart(bool preview, Parameters*) const override;
    void Start() override;

};

} // namespace c6::player_operations
