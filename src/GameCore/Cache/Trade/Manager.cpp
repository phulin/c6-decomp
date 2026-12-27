#include "FixedPointT.inl"
#include "GameCore/Cache/Trade/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "au/GameCore/Cache/Trade/Manager.cpp.h"

namespace {

template<class T>
void ExecuteGameCore(T func) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    func();
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

} // namespace

namespace GameCore::Cache::Trade {

// Linux XP2 RVA 0x27f9320
Manager::Manager() = default;

// Linux XP2 RVA 0x27f9330
Manager::~Manager() = default;

// Linux XP2 RVA 0x27f9340
void Manager::Initialize(const GameCore::Trade::Manager*, bool) {}

// Linux XP2 RVA 0x27f9350
void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Constants1*) {}

// Linux XP2 RVA 0x27f9360
void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Variants1*, bool) {}

// Linux XP2 RVA 0x27f9380
void Manager::Update(const GameCore::Trade::Manager*, bool, bool) {}

// Linux XP2 RVA 0x27f9390
bool Manager::CanStartRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    bool result{};
    // Linux XP2 RVA 0x27fa450
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Edit();
        result = manager.CanStartRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), ignoreCapacity);
    });
    return result;
}

// Linux XP2 RVA 0x27f9410
bool Manager::CanStartRouteWithResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ResourceTypes resourceType) const {
    bool result{};
    // Linux XP2 RVA 0x27fa4b0
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Edit();
        result = manager.CanStartRouteWithResource(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), resourceType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9490
bool Manager::IsRouteAllowed(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    bool result{};
    // Linux XP2 RVA 0x27fa510
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Edit();
        result = manager.IsRouteAllowed(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), ignoreCapacity);
    });
    return result;
}

// Linux XP2 RVA 0x27f9510
GameCore::FixedPoint Manager::CalculateOriginYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa570
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateOriginYieldFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f95b0
void Manager::CalculateOriginYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    // Linux XP2 RVA 0x27fa5f0
    ExecuteGameCore([=] {
        const auto& manager = GameCore::Trade::Manager::Get();
        manager.CalculateOriginYieldsFromPotentialRoute(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9620
GameCore::FixedPoint Manager::CalculateDestinationYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa650
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateDestinationYieldFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f96c0
void Manager::CalculateDestinationYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    GameCore::FixedPoint result;
    // Linux XP2 RVA 0x27fa6d0
    ExecuteGameCore([=] {
        const auto& manager = GameCore::Trade::Manager::Get();
        manager.CalculateDestinationYieldsFromPotentialRoute(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9750
GameCore::FixedPoint Manager::CalculateOriginYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa730
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateOriginYieldFromAttachingResource(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9800
void Manager::CalculateOriginYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType) const {
    // Linux XP2 RVA 0x27fa7b0
    ExecuteGameCore([=] {
        const auto& manager = GameCore::Trade::Manager::Get();
        manager.CalculateOriginYieldsFromAttachingResource(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType);
    });
}

// Linux XP2 RVA 0x27f9870
GameCore::FixedPoint Manager::CalculateDestinationYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa810
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateDestinationYieldFromAttachingResource(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9920
void Manager::CalculateDestinationYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType) const {
    // Linux XP2 RVA 0x27fa890
    ExecuteGameCore([=] {
        const auto& manager = GameCore::Trade::Manager::Get();
        manager.CalculateDestinationYieldsFromAttachingResource(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType);
    });
}

// Linux XP2 RVA 0x27f9990
GameCore::FixedPoint Manager::CalculateOriginYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa8f0
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateOriginYieldFromPath(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9a30
void Manager::CalculateOriginYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    // Linux XP2 RVA 0x27fa970
    ExecuteGameCore([=] {
        const auto& manager = GameCore::Trade::Manager::Get();
        manager.CalculateOriginYieldsFromPath(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9aa0
GameCore::FixedPoint Manager::CalculateDestinationYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa9d0
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateDestinationYieldFromPath(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9b40
void Manager::CalculateDestinationYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    // Linux XP2 RVA 0x27faa50
    ExecuteGameCore([=] {
        const auto& manager = GameCore::Trade::Manager::Get();
        manager.CalculateDestinationYieldsFromPath(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9bb0
GameCore::FixedPoint Manager::CalculateOriginYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27faab0
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Edit();
        result = manager.CalculateOriginYieldFromModifiers(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType, true);
    });
    return result;
}

// Linux XP2 RVA 0x27f9c60
void Manager::CalculateOriginYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield) {
    // Linux XP2 RVA 0x27fab30
    ExecuteGameCore([=] {
        auto& manager = GameCore::Trade::Manager::Edit();
        manager.CalculateOriginYieldsFromModifiers(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType, includeTempRoute, onlyYield);
    });
}

// Linux XP2 RVA 0x27f9cf0
GameCore::FixedPoint Manager::CalculateDestinationYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27faba0
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Edit();
        result = manager.CalculateDestinationYieldFromModifiers(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType, true);
    });
    return result;
}

// Linux XP2 RVA 0x27f9da0
void Manager::CalculateDestinationYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield) {
    // Linux XP2 RVA 0x27fac20
    ExecuteGameCore([=] {
        auto& manager = GameCore::Trade::Manager::Edit();
        manager.CalculateDestinationYieldsFromModifiers(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType, includeTempRoute, onlyYield);
    });
}

// Linux XP2 RVA 0x27f9e30
GameCore::FixedPoint Manager::CalculateOriginReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fac90
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateOriginReligiousPressureFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), religion);
    });
    return result;
}

// Linux XP2 RVA 0x27f9ed0
GameCore::FixedPoint Manager::CalculateDestinationReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fad10
    ExecuteGameCore([=, &result] {
        const auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateDestinationReligiousPressureFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), religion);
    });
    return result;
}

// Linux XP2 RVA 0x27f9f70
GameCore::FixedPoint Manager::CalculateYieldFromOutgoingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fad90
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateYieldFromOutgoingRoutes(
            GameCore::Player::CityID(originCityPlayer, originCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27fa000
GameCore::FixedPoint Manager::CalculateYieldFromIncomingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fadf0
    ExecuteGameCore([=, &result] {
        auto& manager = GameCore::Trade::Manager::Get();
        result = manager.CalculateYieldFromIncomingRoutes(
            GameCore::Player::CityID(originCityPlayer, originCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9370
void Manager::Uninitialize() {}

} // namespace GameCore::Cache::Trade
