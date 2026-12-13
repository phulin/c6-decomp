#pragma once

#include <cstdint>

namespace c6 {

struct ResourceConsumed {
    std::int32_t owner, resource;
    // The weighted pair includes CLIMATE_CO2_PERCENT_FROM_UNITS.
    std::int32_t weighted_q8, turn_weighted_q8, amount_q8, turn_amount_q8;

    ResourceConsumed(std::int32_t player, std::int32_t type, std::int32_t weighted = 0,
                     std::int32_t turn_weighted = 0, std::int32_t raw = 0, std::int32_t turn_raw = 0)
        : owner(player), resource(type), weighted_q8(weighted), turn_weighted_q8(turn_weighted),
          amount_q8(raw), turn_amount_q8(turn_raw) {}
    // Linux XP2 RVA 0x273a130
    ResourceConsumed(ResourceConsumed&&) noexcept = default;
    // Linux XP2 RVA 0x273ac00
    ResourceConsumed(const ResourceConsumed&) = default;
    ResourceConsumed& operator=(const ResourceConsumed&) = default;
    ResourceConsumed& operator=(ResourceConsumed&&) noexcept = default;
    bool operator==(const ResourceConsumed&) const = default;
};

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Game::Climate::CarbonSequestered
namespace GameCore::Game::Climate {
class CarbonSequestered {
public:
    // XP2 declaration 0x2975050
    AutoVariableString toString() const;
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    int m_iAmount;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::NotificationData
namespace GameCore::Game::Climate {
struct NotificationData {
public:
    // XP2 declaration 0x2974d30
    NotificationData();
    int iPlotLocation;  // offset 0x0
    uint32 iNotificationCollectionID;  // offset 0x4
    int iTilesDamaged;  // offset 0x8
    int iPopLost;  // offset 0xc
    int iUnitsLost;  // offset 0x10
    int iFertilityAdded;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::OneOffModel
namespace GameCore::Game::Climate {
class OneOffModel : protected virtual GameCore::Game::Climate::ClimateData {
public:
    // XP2 declaration 0x2730d90
    ~OneOffModel();
    // XP2 declaration 0x2cb74f0
    const GameCore::Game::Climate::OneOff * GetOneOffByID(const GameCore::OneOffID kID) const;
    // No separate body
    uint GetOneOffPlots(const GameCore::OneOffID, GameCore::Game::Climate::PlotIndexVector &) const;
    // XP2 declaration 0x2cb7520
    uint GetOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, GameCore::Game::Climate::PlotIndexVector & kPlots) const;
protected:
    // XP2 declaration 0x2730d20
    OneOffModel();
    // No separate body
    OneOffModel(FAutoArchive &);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Climate::ResourceConsumed
namespace GameCore::Game::Climate {
class ResourceConsumed {
public:
    // XP2 declaration 0x2730940
    GameCore::Game::Climate::ResourceConsumed & operator=(const GameCore::Game::Climate::ResourceConsumed &);
    // XP2 declaration 0x273a1a0
    ResourceConsumed();
    // XP2 declaration 0x273a300
    GameCore::Game::Climate::ResourceConsumed & operator=(GameCore::Game::Climate::ResourceConsumed &&);
    // XP2 declaration 0x2974fe0
    AutoVariableString toString() const;
    GameCore::PlayerTypes m_ePlayer;  // offset 0x0
    GameCore::ResourceTypes m_eResource;  // offset 0x4
    GameCore::FixedPoint m_xAmount;  // offset 0x8
    GameCore::FixedPoint m_xLastTurnAmount;  // offset 0xc
    GameCore::FixedPoint m_xRawAmount;  // offset 0x10
    GameCore::FixedPoint m_xRawLastTurnAmount;  // offset 0x14
};
}
#endif // XP2 scaffold
