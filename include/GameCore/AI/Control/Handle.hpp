#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <memory>
#include <optional>

namespace Simulation::Initialization { struct Initializer; struct PlayerStorage; }
namespace Simulation::AICities { struct ContractOwner; }

namespace GameCore::AI::Control {

class Handle {
public:
    GameCore::AI::Control::Contract * operator->();
    bool operator==(const GameCore::AI::Control::Contract * rhs) const;
    bool operator!=(const GameCore::AI::Control::Contract * rhs) const;
    const GameCore::AI::Control::Contract * operator->() const;
    template<class T> const T* As() const;
    template<class T> T* As();
    Handle();
    // Supply the simulator game for a player/ID-only subscription.
    explicit Handle(Simulation::Initialization::Initializer& game);
    explicit operator bool() const { return m_contract != nullptr; }
    ~Handle();
    void Release();
    Handle(GameCore::AI::Control::Handle && other);
    GameCore::AI::Control::Handle & operator=(GameCore::AI::Control::Handle && rhs);
    Handle(const GameCore::AI::Control::Handle & other);
    void Subscribe(GameCore::AI::Control::Contract * contract);
    GameCore::AI::Control::Handle & operator=(const GameCore::AI::Control::Handle & rhs);
    void InitializePostLoad();
    void Subscribe(GameCore::PlayerTypes player, GameCore::IDType id);
    GameCore::AI::Control::Contract * get();
    const GameCore::AI::Control::Contract * get() const;
    // XP2 declaration 0x2018560
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
private:
    GameCore::AI::Control::Contract * m_contract;  // 0x0
    GameCore::PlayerTypes m_player;  // 0x8
    GameCore::IDType m_id;  // 0xc
    // A detached factory request has no game yet. Once bound, an expired
    // player view means shutdown, even for a request with no player ID.
    std::optional<std::weak_ptr<Simulation::Initialization::PlayerStorage>> players;
    std::shared_ptr<Simulation::AICities::ContractOwner> ownership;
    Manager* control(PlayerTypes player, bool requireMapping) const;
};

extern template const UnitRequestContract* Handle::As<UnitRequestContract>() const;
extern template UnitRequestContract* Handle::As<UnitRequestContract>();

// XP2 declaration 0x26d1670
template<> const TechResearchContract* Handle::As<TechResearchContract>() const;
// XP2 declaration 0x26d1690
template<> const CivicResearchContract* Handle::As<CivicResearchContract>() const;
// XP2 declaration 0x26d16b0
template<> TechResearchContract* Handle::As<TechResearchContract>();
// XP2 declaration 0x26d1760
template<> CivicResearchContract* Handle::As<CivicResearchContract>();
// XP2 declaration 0x26e0200
template<> const PurchasePlotContract* Handle::As<PurchasePlotContract>() const;
// XP2 declaration 0x26e0210
template<> PurchasePlotContract* Handle::As<PurchasePlotContract>();
// XP2 declaration 0x2702ed0
template<> DiplomaticActionContract* Handle::As<DiplomaticActionContract>();

} // namespace GameCore::AI::Control
