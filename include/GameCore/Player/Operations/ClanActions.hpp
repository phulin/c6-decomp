#pragma once

#include "Localization/String.hpp"

#include "XP2/Types.hpp"

#include "GameCore/Barbarian/ClansManager.hpp"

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

public:
    // XP2 declaration 0x26a5620
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    ~HireClan() override;
};

struct InciteClan final : BaseHandler {
    ClanActions& actions;
    explicit InciteClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    [[nodiscard]] Id GetAgainstPlayer(const BarbarianTribe&) const;
    bool CanStart(bool preview, Parameters*) const override;
    void Start() override;

public:
    // XP2 declaration 0x26a5fc0
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    ~InciteClan() override;
};

struct RansomClan final : BaseHandler {
    ClanActions& actions;
    explicit RansomClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    bool CanStart(bool preview, Parameters*) const override;
    void Start() override;

public:
    // XP2 declaration 0x26a6950
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    ~RansomClan() override;
};

} // namespace c6::player_operations
