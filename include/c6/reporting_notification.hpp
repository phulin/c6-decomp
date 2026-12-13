#pragma once

#include "c6/blocking.hpp"

namespace c6::reporting {

struct Type {
    DecisionType kind;
    std::uint32_t subtype = 0;
};

struct Value {
    std::uint32_t key;
    using Variant = std::variant<std::int32_t, bool, PlotCoord, NotificationTarget>;
    Variant value;

    Value(std::uint32_t key, std::int32_t i) : key(key), value(i) {}
    Value(std::uint32_t key, bool flag) : key(key), value(flag) {}
    // Linux XP2 RVA 0x2d4cd70
    Value(std::uint32_t key, const NotificationTarget& target) : key(key), value(target) {}
    // Linux XP2 RVA 0x2d4cdd0
    Value(std::uint32_t key, const PlotCoord& plot) : key(key), value(plot) {}
    // Linux XP2 RVA 0x2d4b2b0
    [[nodiscard]] const Variant& GetValue() const { return value; }
};

struct Recipient {
    NotificationManager& manager;
    const PlayerDecisions& player;
    const NotificationUpdate& update;
    NotificationEffects& effects;
    std::span<const AutoDecision> definitions;
    const Map* map = nullptr;
};

void RegisterDuplicateChecks(NotificationManager&);
NotificationTarget Send(const Recipient&, Type);
NotificationTarget Send(const Recipient&, Type, NotificationTarget);
NotificationTarget Send(const Recipient&, Type, NotificationTarget, const std::string&, const std::string&);
NotificationTarget Send(const Recipient&, Type, NotificationTarget, PlotCoord, const std::string&, const std::string&);
NotificationTarget Send(const Recipient&, Type, PlotCoord);
NotificationTarget Send(const Recipient&, Type, PlotCoord, const std::string&, const std::string&);
NotificationTarget Send(const Recipient&, Type, const std::string&, const std::string&, Value);
NotificationTarget Send(const Recipient&, Type, const std::string&, const std::string&, Value, Value);
NotificationTarget Send(const Recipient&, Type, const std::string&, const std::string&, Value, Value, Value, Value);
NotificationTarget Send(const Recipient&, Type, const NotificationParameters&);
NotificationTarget Send(const Recipient&, Type, const std::string&, const std::string&, const NotificationParameters&);

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Type
namespace GameCore::Reporting::Notification {
struct Type {
public:
    // XP2 declaration 0x242b880
    Type(uint hType);
    // No separate body
    Type(uint, uint);
    uint m_hType;  // offset 0x0
    uint m_hSubType;  // offset 0x4
};
}
#endif // XP2 scaffold
