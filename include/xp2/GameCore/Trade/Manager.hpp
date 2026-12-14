#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Trade {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2c05290
    static GameCore::Trade::Manager * CreateComponent();
    // XP2 declaration 0x2c05570
    virtual ~Manager();
private:
    // XP2 declaration 0x2c055e0
    void InitializeLogging() const;
    // XP2 declaration 0x2c06420
    void LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
public:
    // XP2 declaration 0x2c0bf20
    // DWARF: static FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static xp2::Type<"FAutoArchive"> * CreateEdge(xp2::Type<"FAutoArchiveHeader"> & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2c0bf50
    // DWARF: static bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    static bool DestroyEdge(xp2::Type<"FAutoArchiveHeader"> & destroyArchive);
    // XP2 declaration 0x2c0bf70
    // DWARF: static void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
    static void EdgeVertexesChanged(xp2::Type<"FAutoVariableBase"> * desyncedVariableBase);
private:
    // XP2 declaration 0x2c0bf90
    void LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0c740
    void LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const;
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const int"> GAME_TRADEMANAGER_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Trade::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<int, GameCore::Trade::Manager>"> m_iTotalRoutesCreated;  // 0xb0
    xp2::Type<"GameCore::Trade::Graph"> m_kGraph;  // 0xc8
    xp2::Type<"std::__1::vector<GameCore::Trade::Route, std::__1::allocator<GameCore::Trade::Route> >"> m_tempRoutes;  // 0x228
    xp2::Type<"GameCore::Message::Handle"> m_onUnitDestroyed;  // 0x240
    xp2::Type<"GameCore::Message::Handle"> m_onCityDestroyed;  // 0x250
    xp2::Type<"GameCore::Message::Handle"> m_onPlayerDestroyed;  // 0x260
    xp2::Type<"GameCore::Message::Handle"> m_onWarDeclared;  // 0x270
};

} // namespace xp2::GameCore::Trade
