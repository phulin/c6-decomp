#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/Message/Handle.hpp"
#include "RecycledIDContainer.hpp"

#include <functional>
#include <map>
#include <memory>
#include <variant>
#include <vector>

namespace Simulation::AICities { struct ContractOwner; }
namespace Simulation::Initialization { struct PlayerStorage; struct StartingGrants; }

namespace Simulation {

struct NpcUnit {
    std::uint32_t controller = 0xffffffff;
    std::int32_t tribe = -1, build_charges = 0, ai_type = -1;
    PlotCoord location{-9999, -9999};
    // Optional live record, owned by the player's unit roster.
    GameCore::Unit::Instance* record = nullptr;
    [[nodiscard]] std::int32_t GetAIType() const;
    void SetAIType(std::int32_t);
    void SetBarbarianTribeIndex(std::int32_t);
};

class TurnEffects;

enum class OffTurnStatus : std::int32_t { idle, more, stop };

}

namespace GameCore::AI::Control {

struct Manager {
    using CheckTime = std::function<Simulation::OffTurnStatus()>;
    using OffTurnListener = std::function<Simulation::OffTurnStatus(CheckTime)>;
    using Listener = std::function<void(std::int32_t, bool, GameCore::Random&)>;
    enum class Step { start_timer, lock, process_ai, wait, unlock, report, end_processing };
    using ControllerList = RecycledIDContainer<Instance, 8, 16>;
    std::int32_t player = -1, priority = -1;
    bool human = false, running_as_human = false, has_out_of_turn_processing = false;
    std::vector<Simulation::NpcUnit*> units{};
    ControllerList controllers{}; // 0x118
    std::uint32_t removing = 0xffffffff;
    bool suppress_off_turn = false;
    bool initialized = false;
    FAutoArchiveClassContainer<Manager> m_syncArchive{*this, "AI::Control::Manager"};
    std::function<bool(std::int32_t)> begin_signal{};
    std::vector<std::function<bool(std::int32_t)>> update{};
    std::vector<std::function<void(std::int32_t)>> finish{};
    Simulation::TurnEffects* timing = nullptr;
    std::function<double()> elapsed_seconds{};
    std::vector<std::variant<GameCore::Barbarian::Manager*, GameCore::FreeCities::Manager*, Listener>> listeners{};
    std::function<void(Step)> run{};
    std::function<bool()> off_turn_signal{};
    std::vector<std::function<bool(std::int32_t)>> begin{};
    std::vector<OffTurnListener> off_turn{};
    CheckTime check_time{};
    // A registration may outlive its control. Both remain at stable addresses.
    std::shared_ptr<void> signal_lifetime = std::make_shared<int>();
    // Copies of cached callbacks expire together on reload or teardown.
    std::shared_ptr<void> turn_cache{};
    void clearTurns();
    [[nodiscard]] bool DispatchOffTurn(bool activating = false);
    [[nodiscard]] Instance* Find(GameCore::IDType id);
    [[nodiscard]] const Instance* Find(GameCore::IDType id) const;
    [[nodiscard]] std::int32_t GetPlayer() const noexcept;
    [[nodiscard]] bool HasOutOfTurnProcessing() const noexcept;
    [[nodiscard]] bool IsDoneTurn() const noexcept;
    void DestroyController(std::uint32_t id);
    void DestroyController(Instance* controller);
    void FreeUnits(std::uint32_t id);
    void GetMyUnits(std::uint32_t controller, std::vector<std::uint32_t>& result) const;
    void BeginTurn();
    void DoTurn(bool active, GameCore::Random& gameplay);
    void DoTurnDeactivate(bool final);
    void DoTurnActivate(bool first, GameCore::Random& gameplay);

public:
    GameCore::Player::Instance* owner{};
    std::vector<std::shared_ptr<Simulation::AICities::ContractOwner>> contracts{};
    std::weak_ptr<Simulation::Initialization::PlayerStorage> players;
    GameCore::Message::Handle m_unitCreatedHandle; // 0x190
    Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    ~Manager();
    bool IsInitialized() const;
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
    void Uninitialize();
    void Initialize(GameCore::Player::Instance * player);
    void InitArchive();
    void OnUnitCreated(GameCore::Unit::Instance * unit);
    void OnPlayerConnectionChange(GameCore::PlayerTypes player);
    void InitializePostLoad();
    GameCore::AI::Control::Instance * CreateController(GameCore::AI::Control::Callbacks * functionoid);
    void SubmitContract(GameCore::AI::Control::Handle & contract);
    void DirectlyAddContract(GameCore::AI::Control::Contract * contract);

    void RemoveContract(unsigned id);

    GameCore::AI::Control::Contract * FindContract(unsigned id);

    bool CheckContract(unsigned id) const;

    void GetMyCities(unsigned id, GameCore::IdList & cityList) const;
    void RecruitUnits(const GameCore::Player::Instance& owner, Simulation::Initialization::StartingGrants& grants,
                      GameCore::AI::Control::ControlPriority priority, std::uint32_t id,
                      GameCore::AI::Control::UnitEvaluator* evaluator, int value, bool overrideLocks) const;
    Simulation::NpcUnit* findUnit(std::uint32_t id) const;

    // Stable storage for starting units and replacements outside the NPC spawn adapter.
    std::map<std::uint32_t, Simulation::NpcUnit> upgradeViews{};
    Simulation::NpcUnit& trackUpgrade(GameCore::Unit::Instance& unit);
    void retireUnit(GameCore::Unit::Instance& unit);
    void AssignCity(GameCore::IDType cityId, GameCore::IDType controlId) const;
};

} // namespace GameCore::AI::Control

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Control::Manager::ControllerList&);
IStream& operator>>(IStream&, GameCore::AI::Control::Manager::ControllerList&);
} // namespace Serialization
