#pragma once

#include "XP2/Types.hpp"
#include <vector>

namespace Simulation::Components { struct Game; }

namespace GameCore::Cache::Trade {

class Manager {
public:
    Manager();
    ~Manager();
    // XP2 declaration 0x27f9340
    void Initialize(const GameCore::Trade::Manager * pkTradeManager, bool bInitailizeChildObjects);
    // XP2 declaration 0x27f9350
    // DWARF: static void Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Constants1 * pkData);
    static void Fill(const GameCore::Trade::Manager * pkTradeManager, xp2::Type<"GameCore::TradeManager::Reflection::Constants1"> * pkData);
    // XP2 declaration 0x27f9360
    // DWARF: static void Fill(const GameCore::Trade::Manager * pkTradeManager, GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged);
    static void Fill(const GameCore::Trade::Manager * pkTradeManager, xp2::Type<"GameCore::TradeManager::Reflection::Variants1"> * pkData, bool bOnlyChanged);
    // XP2 declaration 0x27f9370
    void Uninitialize();
    // XP2 declaration 0x27f9380
    void Update(const GameCore::Trade::Manager * pkTradeManager, bool bUpdateChildObjects, bool bSyncCheck);
    bool CanStartRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const;
    bool CanStartRouteWithResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ResourceTypes resourceType) const;
    bool IsRouteAllowed(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const;
    int32_t CalculateOriginYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const;
    void CalculateOriginYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const;
    int32_t CalculateDestinationYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const;
    void CalculateDestinationYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const;
    int32_t CalculateOriginYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const;
    void CalculateOriginYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType) const;
    int32_t CalculateDestinationYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const;
    void CalculateDestinationYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType) const;
    int32_t CalculateOriginYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const;
    void CalculateOriginYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const;
    int32_t CalculateDestinationYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const;
    void CalculateDestinationYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields) const;
    int32_t CalculateOriginYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const;
    void CalculateOriginYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield);
    int32_t CalculateDestinationYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const;
    void CalculateDestinationYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, std::vector<int32_t>* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield);
    int32_t CalculateOriginReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const;
    int32_t CalculateDestinationReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const;
    int32_t CalculateYieldFromOutgoingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const;
    int32_t CalculateYieldFromIncomingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const;
    // XP2 declaration 0x27fa090
    bool GetTradeRoutePath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::Cache::Trade::MovementNodeArray & pathPlots);
    // Borrow the live component registry used by the gameplay instance.
    void Bind(Simulation::Components::Game& game) { components = &game; }
private:
    Simulation::Components::Game* components = nullptr;
    xp2::Type<"GameCore::TradeManager::Reflection::Constants1"> m_kConstants;  // 0x0
    xp2::Type<"GameCore::TradeManager::Reflection::Variants1"> m_kVariants;  // 0x1
};

} // namespace GameCore::Cache::Trade
