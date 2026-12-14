#pragma once

#include "xp2/types.hpp"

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

public:
    // XP2 declaration 0x2d4b2a0
    unsigned int GetKey() const;
    // XP2 declaration 0x2d4c920
    void Destruct();
    // XP2 declaration 0x2d4c970
    static void Construct(unsigned int key, bool bValue);
    // XP2 declaration 0x2d4c9b0
    static void Construct(unsigned int key, int32_t iValue);
    // XP2 declaration 0x2d4c9f0
    static void Construct(unsigned int key, uint32_t uiValue);
    // XP2 declaration 0x2d4ca30
    static void Construct(unsigned int key, float fValue);
    // XP2 declaration 0x2d4ca80
    static void Construct(unsigned int key, int64_t iValue);
    // XP2 declaration 0x2d4cac0
    static void Construct(unsigned int key, uint64_t uiValue);
    // XP2 declaration 0x2d4cb00
    static void Construct(unsigned int key, const char * pszString);
    // XP2 declaration 0x2d4cb40
    // DWARF: Value(uint key, const char16 * pszString);
    static void Construct(unsigned int key, const ::xp2::Type<"char16"> * pszString);
    // XP2 declaration 0x2d4cb90
    static void Construct(unsigned int key, const bool * pbValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cbe0
    static void Construct(unsigned int key, const int32_t * piValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cc30
    static void Construct(unsigned int key, const uint32_t * puiValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cc80
    static void Construct(unsigned int key, const int64_t * piValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4ccd0
    static void Construct(unsigned int key, const uint64_t * puiValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4cd20
    static void Construct(unsigned int key, const float * pfValue, unsigned int uiElementCount);
    // XP2 declaration 0x2d4ce30
    // DWARF: Value(uint key, const Data::TypedVariant & kVariant);
    static void Construct(unsigned int key, const ::xp2::Type<"Data::TypedVariant"> & kVariant);
    // XP2 declaration 0x2d4ce80
    // DWARF: Value(uint key, Data::TypedVariant * pkVariant);
    static void Construct(unsigned int key, ::xp2::Type<"Data::TypedVariant"> * pkVariant);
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
