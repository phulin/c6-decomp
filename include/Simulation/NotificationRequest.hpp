#pragma once

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"

#include <cstdint>
#include <map>
#include <optional>
#include <string>
#include <variant>

namespace GameCore::Reporting::Notification { struct DiplomacySession; }
namespace Data { class TypedVariantVectorMap; }
namespace GameCore::Map { struct IInstance; }

namespace Simulation {

// Input after variant conversion. Nested coordinates require a valid pair,
// while a directly typed PlotCoord is assigned even if invalid.
struct NotificationParameters {
    struct Coordinates {
        std::optional<std::int32_t> x{}, y{};
    };
    std::variant<std::monostate, Coordinates, PlotCoord, std::int32_t> location{};
    std::optional<GameCore::Player::ComponentID> target{};
    std::optional<bool> auto_activate{}, bypass_severity{};
    std::optional<std::uint32_t> group{}, severity{};
    bool check_expiry_on_add = false;
    std::optional<std::int32_t> expire_delta{};
    bool expires_this_turn = false, expires_next_turn = false;
    bool can_user_dismiss = true, allow_duplicates = false;
    std::optional<std::int32_t> duplicate_key{};
    std::int32_t defeated_player = -1;
    bool request_defeat_session = false;
    std::map<std::uint32_t, std::int32_t> integers{};
    std::optional<std::string> message{}, summary{};
    void SetInteger(std::uint32_t key, std::int32_t value);
};

struct NotificationRequest {
    bool automatic = true;
    NotificationParameters parameters{};
    const GameCore::Map::IInstance* map = nullptr;
    const Data::TypedVariantVectorMap* values = nullptr;
    const GameCore::Reporting::Notification::DiplomacySession* diplomacy = nullptr;
};

} // namespace Simulation
