#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Player/ComponentID.hpp"

#include "Simulation/DecisionType.hpp"
#include "Data/TypedVariant.hpp"

#include <span>
#include <string>

namespace Simulation {
struct SavedText;
struct AutoDecision;
struct NotificationParameters;
struct NotificationUpdate;
class NotificationEffects;
struct PlayerDecisions;
}

namespace Simulation::Reporting {

struct Type {
    DecisionType kind;
    std::uint32_t subtype = 0;
};

}

namespace GameCore::Reporting {

struct Value {
    std::uint32_t key;
    Data::TypedVariant value;

    unsigned int GetKey() const;
    [[nodiscard]] const Data::TypedVariant& GetValue() const;
    ~Value();
    Value(unsigned int key, bool bValue);
    Value(unsigned int key, int32_t iValue);
    Value(unsigned int key, uint32_t uiValue);
    Value(unsigned int key, float fValue);
    Value(unsigned int key, int64_t iValue);
    Value(unsigned int key, uint64_t uiValue);
    Value(unsigned int key, const char * pszString);
    Value(unsigned int key, const char16_t * pszString);
    Value(unsigned int key, const bool * pbValue, unsigned int uiElementCount);
    Value(unsigned int key, const int32_t * piValue, unsigned int uiElementCount);
    Value(unsigned int key, const uint32_t * puiValue, unsigned int uiElementCount);
    Value(unsigned int key, const int64_t * piValue, unsigned int uiElementCount);
    Value(unsigned int key, const uint64_t * puiValue, unsigned int uiElementCount);
    Value(unsigned int key, const float * pfValue, unsigned int uiElementCount);
    Value(unsigned int key, const GameCore::Player::ComponentID& target);
    Value(unsigned int key, const Simulation::PlotCoord& plot);
    Value(unsigned int key, const ::Data::TypedVariant & kVariant);
    Value(unsigned int key, ::Data::TypedVariant * pkVariant);
};

namespace Notification {
Player::ComponentID Send(PlayerTypes, Type, const Value&, const Value&);
Player::ComponentID Send(PlayerTypes, Type, const Value&, const Value&, const Value&);
Player::ComponentID Send(PlayerTypes, Type, const Simulation::PlotCoord&, const Simulation::SavedText& message,
                         const Simulation::SavedText& summary);
} // namespace Notification

} // namespace GameCore::Reporting

namespace Simulation::Reporting {

struct Recipient {
    GameCore::Reporting::Notification::Manager& manager;
    const PlayerDecisions& player;
    const NotificationUpdate& update;
    NotificationEffects& effects;
    std::span<const AutoDecision> definitions;
    const GameCore::Map::IInstance* map = nullptr;
};

GameCore::Player::ComponentID Send(const Recipient&, Type);
GameCore::Player::ComponentID Send(const Recipient&, Type, GameCore::Player::ComponentID);
GameCore::Player::ComponentID Send(const Recipient&, Type, GameCore::Player::ComponentID, const std::string&, const std::string&);
GameCore::Player::ComponentID Send(const Recipient&, Type, GameCore::Player::ComponentID, PlotCoord, const std::string&, const std::string&);
GameCore::Player::ComponentID Send(const Recipient&, Type, PlotCoord);
GameCore::Player::ComponentID Send(const Recipient&, Type, PlotCoord, const std::string&, const std::string&);
GameCore::Player::ComponentID Send(const Recipient&, Type, const std::string&, const std::string&, GameCore::Reporting::Value);
GameCore::Player::ComponentID Send(const Recipient&, Type, const std::string&, const std::string&, GameCore::Reporting::Value, GameCore::Reporting::Value);
GameCore::Player::ComponentID Send(const Recipient&, Type, const std::string&, const std::string&, GameCore::Reporting::Value, GameCore::Reporting::Value, GameCore::Reporting::Value, GameCore::Reporting::Value);
GameCore::Player::ComponentID Send(const Recipient&, Type, const NotificationParameters&);
GameCore::Player::ComponentID Send(const Recipient&, Type, const std::string&, const std::string&, const NotificationParameters&);

} // namespace Simulation::Reporting
