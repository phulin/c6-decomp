#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x26a5620
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    ::xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a5780
    bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a5790
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a58b0
    void Destruct();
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
    ::xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    // XP2 declaration 0x26a60e0
    bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a60f0
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6230
    void Destruct();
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
    ::xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a6a20
    bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a6a30
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6b50
    void Destruct();
};

} // namespace c6::player_operations
