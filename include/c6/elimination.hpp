#pragma once

#include "c6/city_transfer.hpp"
#include "c6/espionage.hpp"
#include "c6/game_components.hpp"
#include "c6/team_victory.hpp"

namespace c6::emergency { struct Manager; }

namespace c6::elimination {

using initialization::Hash;
using initialization::Id;
using found_city::Record;
using victory::Player;
using victory::Unsubscribe;

struct PlayerRules final : components::Component {
    Hash last_read_version = 0;
    std::function<void(Hash event, Hash reason, Hash key, Id)> report{};
    std::function<void(initialization::Player&, Hash)> introduced{};
    void Initialize() override;
    void InitializePostLoad() override;
    [[nodiscard]] Hash GetID() const;
    void PlayerIntroduced(initialization::Initializer&, Id player, Hash reason);

#if 0 // XP2 scaffold
// GameCore::Rules::Players::Instance
// Native base: public GameCore::Rules::Players::Shared::Instance
// Native base: public GameCore::Rules::IInstance
// Native 0x8: uint m_uiLastReadVersion;
public:
    // XP2 declaration 0x2bf2000
    virtual ~PlayerRules();  // virtual slot 0
    // XP2 declaration 0x2bf13b0
    PlayerRules();
    // XP2 declaration 0x2bf1380
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bf13a0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bf1420
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bf13e0
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bf13f0
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
    // XP2 declaration 0x2bf18f0
    Localization::String GetWarmongerLevel(int iWarmongerPoints);
#endif // XP2 scaffold
};

struct CapturedSpy {
    Id owner;
    Hash type;
    Id name, level;
    std::vector<Id> promotions{};
    Id legacy_promotion = -1; // Independent of the vector even in current saves.
    [[nodiscard]] bool OwnedBy(Id player) const;
};

struct Captivity {
    std::vector<CapturedSpy> spies{};
    [[nodiscard]] Hash GetNumSpiesCaptured() const;
    [[nodiscard]] const CapturedSpy* GetNthCapturedSpy(Id index) const;
    [[nodiscard]] const std::vector<CapturedSpy>& GetCapturedSpies() const;
    void AddCapturedSpy(const UnitExperience&, const initialization::StartingGrants&);
    const CapturedSpy* GetCapturedSpy(Id owner, Id name) const;
    void RemoveCapturedSpy(Id owner, Id name);
    void OnPlayerDestroyed(Id owner);
};

// Local synchronous subscriptions for the victory manager and its leaves.
// A listener may release itself or another pending listener during delivery.
template<class T>
class Signal {
    using Callback = std::function<void(T)>;
    std::vector<std::shared_ptr<Callback>> slots_;
public:
    Unsubscribe Subscribe(Callback fn) {
        std::erase_if(slots_, [](const auto& slot) { return !*slot; });
        auto slot = std::make_shared<Callback>(std::move(fn));
        slots_.push_back(slot);
        return [slot] { *slot = {}; };
    }

    void Emit(T value) const {
        const auto snapshot = slots_;
        for (const auto& slot : snapshot) {
            if (auto invoke = *slot) invoke(value);
        }
    }
};

// One host per initialized game, kept at a stable address. The caller owns the
// VictoryManager and supplies its definitions and the destruction signal sites.
struct World final : victory::VictoryEffects, victory::DefeatEffects {
    city_transfer::World& transfers;
    initialization::Initializer& game;
    TurnEffects& turns;
    emergency::Manager* emergencies = nullptr;
    PlayerRules rules{};
    bool occupied_forever = false;
    victory::TeamWorld teams{game, transfers};
    victory::DiplomaticPoints diplomatic_points;
    std::array<Captivity, 64> captivity{};
    std::array<PlayerEspionage*, 64> espionage{};

    std::function<void(Id, const Record&)> city_ceded{};
    std::function<void(Id)> destroyed{};
    std::function<void(Id, bool)> report_alive{};
    std::function<void(Id, Hash reason)> report_revived{};
    std::function<void(Id, Id)> team_won{};
    std::function<void(victory::Event, Id, Id)> report{};
    std::function<void(Id, Id, Hash)> request_session{};
    std::function<std::shared_ptr<victory::RequirementSet>(victory::Scope, Id, Id)> other_set{};

    World(city_transfer::World&, TurnEffects&);
    World(const World&) = delete;
    World& operator=(const World&) = delete;

    [[nodiscard]] bool IsAlive(Id player) const;
    [[nodiscard]] bool WasEverAlive(Id player) const;
    [[nodiscard]] const Record* GetCapitalCity(Id owner) const;
    void SetAlive(Id player, bool alive);
    void OnPlayerDefeated(Id listener, Id player, Id defeat);
    void PlayerDefeated(Id listener, Id player, Id defeat);
    void ReturnAllCapturedSpies(Id captor);
    void OnCityLiberated(Id listener, Id liberator, const Record*);
    void CityLiberated(Id listener, const Record*, Hash reason);

    // Victory signal and roster bindings. Pass the victim while still
    // addressable, with the roster in its state at signal delivery.
    // Bind CityDestroyed to transfer Step::destroying, and UnitDestroyed
    // to founding Step::delayed_death. Both run before container removal.
    void CityDestroyed(Record&);
    void UnitDestroyed(const initialization::StartingUnit&);
    Unsubscribe SubscribePlayer(std::function<void(const Player&)>) override;
    Unsubscribe SubscribeCityDestroyed(std::function<void(const victory::DefeatCity*)>) override;
    Unsubscribe SubscribeUnitDestroyed(std::function<void(const victory::DefeatUnit*)>) override;
    std::shared_ptr<victory::RequirementSet> GetRequirementSet(victory::Scope, Id, Id) override;
    const victory::DefeatRoster* GetRoster(Id) const override;
    const Player* GetValidPlayer(Id) const override;
    std::span<const Player* const> GetAlive() const override;
    std::span<const Player* const> GetAliveMajors() const override;
    Id GetLocalPlayer() const override;
    bool HasMet(Id, Id) const override;
    bool IsAtWarWith(Id, Id) const override;
    void TeamWon(Id, Id) override;
    void PlayerDefeated(Id, Id) override;
    void Report(victory::Event, Id, Id) override;
    void RequestSession(Id, Id, Hash) override;

private:
    Signal<const Player&> revived_;
    Signal<const victory::DefeatCity*> city_destroyed_;
    Signal<const victory::DefeatUnit*> unit_destroyed_;
    mutable std::array<Player, 64> players_{};
    mutable std::vector<const Player*> alive_, majors_;
    // Temporary projections used only during a synchronous leaf test.
    mutable std::vector<victory::DefeatCity> cities_;
    mutable std::vector<victory::DefeatUnit> units_;
    mutable victory::DefeatRoster roster_{};
};

} // namespace c6::elimination

#if 0 // XP2 scaffold
// Free functions and template instantiations
    // XP2 declaration 0x2bf1370  stock game-access
    // DWARF Rules_Player.cpp:60
    GameCore::Rules::Players::Instance & GameCore::Rules::Players::Get();
#endif // XP2 scaffold
