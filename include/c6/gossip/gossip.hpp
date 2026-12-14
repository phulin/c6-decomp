#pragma once

#include "c6/contact/contact.hpp"

namespace c6::spy_operations { struct World; }

namespace c6::gossip {
using diplomacy::Int;

class TurnVisibility {
public:
    TurnVisibility() noexcept;
    TurnVisibility(const TurnVisibility&) noexcept;
    TurnVisibility& operator=(const TurnVisibility&) = default;
    bool operator==(const TurnVisibility&) const = default;
    void SetTurn(Int) noexcept;
    void SetViewingPlayer(Int) noexcept;
    void SetViewedPlayer(Int) noexcept;
    void SetVisibility(Int) noexcept;
    void SetSource(Int) noexcept;
    void SetSourceNameIndex(Int) noexcept;
    [[nodiscard]] Int GetTurn() const noexcept;
    [[nodiscard]] Int GetViewingPlayer() const noexcept;
    [[nodiscard]] Int GetViewedPlayer() const noexcept;
    [[nodiscard]] Int GetVisibility() const noexcept;
    [[nodiscard]] Int GetSource() const noexcept;
    [[nodiscard]] Int GetSourceNameIndex() const noexcept;

private:
    std::uint16_t turn;
    std::int8_t viewing, viewed, visibility, source;
    Int name;

};

struct Manager {
    contact::Manager& contacts;
    TurnVisibility fallback{};
    std::vector<TurnVisibility> history{};
    const spy_operations::World* spies = nullptr;
    std::function<void(const initialization::Player*, const initialization::Player*)> changed{};

    [[nodiscard]] const TurnVisibility& GetMostRecent(Int viewing, Int viewed) const;
    Int ChooseNewSource(Int viewing, Int origin);
    void AddTurnVisibility(TurnVisibility);

};

} // namespace c6::gossip
