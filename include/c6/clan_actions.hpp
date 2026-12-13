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

#if 0 // XP2 scaffold
// GameCore::Player::Operations::HireClan
public:
    // XP2 declaration 0x26a58b0
    virtual ~HireClan();  // virtual slot 0
    // XP2 declaration 0x26a5620
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;  // virtual slot 9
    // XP2 declaration 0x26a5780
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x26a5790
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
#endif // XP2 scaffold
};

struct InciteClan final : BaseHandler {
    ClanActions& actions;
    explicit InciteClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    [[nodiscard]] Id GetAgainstPlayer(const BarbarianTribe&) const;
    bool CanStart(bool preview, Parameters*) const override;
    void Start() override;

#if 0 // XP2 scaffold
// GameCore::Player::Operations::InciteClan
public:
    // XP2 declaration 0x26a6230
    virtual ~InciteClan();  // virtual slot 0
    // XP2 declaration 0x26a5fc0
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;  // virtual slot 9
    // XP2 declaration 0x26a60e0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x26a60f0
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
#endif // XP2 scaffold
};

struct RansomClan final : BaseHandler {
    ClanActions& actions;
    explicit RansomClan(ClanActions&);
    [[nodiscard]] static Handler Create(ClanActions&);
    bool MakeRequest(Id, const Parameters&, Request*) const override;
    bool CanStart(bool preview, Parameters*) const override;
    void Start() override;

#if 0 // XP2 scaffold
// GameCore::Player::Operations::RansomClan
public:
    // XP2 declaration 0x26a6b50
    virtual ~RansomClan();  // virtual slot 0
    // XP2 declaration 0x26a6950
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;  // virtual slot 9
    // XP2 declaration 0x26a6a20
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x26a6a30
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
#endif // XP2 scaffold
};

} // namespace c6::player_operations
