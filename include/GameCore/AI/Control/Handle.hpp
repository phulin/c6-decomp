#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <memory>
#include <optional>

namespace Simulation::Initialization { struct Initializer; struct PlayerStorage; }
namespace Simulation::AICities { struct ContractOwner; }

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::Control::Handle&);
IStream& operator>>(IStream&, GameCore::AI::Control::Handle&);
}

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
    explicit operator bool() const;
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
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const Handle&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Handle&);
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

extern template const TechResearchContract* Handle::As<TechResearchContract>() const;
extern template const CivicResearchContract* Handle::As<CivicResearchContract>() const;
extern template TechResearchContract* Handle::As<TechResearchContract>();
extern template CivicResearchContract* Handle::As<CivicResearchContract>();
extern template const PurchasePlotContract* Handle::As<PurchasePlotContract>() const;
extern template PurchasePlotContract* Handle::As<PurchasePlotContract>();
extern template DiplomaticActionContract* Handle::As<DiplomaticActionContract>();

} // namespace GameCore::AI::Control
