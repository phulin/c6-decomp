#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

namespace {

template<class T>
void ExecuteGameCore(T func) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    func();
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
}

} // namespace

namespace GameCore::Cache::Trade {

// Linux XP2 RVA 0x27f9390
bool Manager::CanStartRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    bool result{};
    // Linux XP2 RVA 0x27fa450
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Edit().CanStartRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), ignoreCapacity);
    });
    return result;
}

// Linux XP2 RVA 0x27f9410
bool Manager::CanStartRouteWithResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ResourceTypes resourceType) const {
    bool result{};
    // Linux XP2 RVA 0x27fa4b0
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Edit().CanStartRouteWithResource(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), resourceType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9490
bool Manager::IsRouteAllowed(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, bool ignoreCapacity) const {
    bool result{};
    // Linux XP2 RVA 0x27fa510
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Edit().IsRouteAllowed(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), ignoreCapacity);
    });
    return result;
}

// Linux XP2 RVA 0x27f9510
GameCore::FixedPoint Manager::CalculateOriginYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa570
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateOriginYieldFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f95b0
void Manager::CalculateOriginYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    // Linux XP2 RVA 0x27fa5f0
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Get().CalculateOriginYieldsFromPotentialRoute(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9620
GameCore::FixedPoint Manager::CalculateDestinationYieldFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa650
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateDestinationYieldFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f96c0
void Manager::CalculateDestinationYieldsFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    GameCore::FixedPoint result;
    // Linux XP2 RVA 0x27fa6d0
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Get().CalculateDestinationYieldsFromPotentialRoute(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9750
GameCore::FixedPoint Manager::CalculateOriginYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa730
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateOriginYieldFromAttachingResource(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9800
void Manager::CalculateOriginYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType) const {
    // Linux XP2 RVA 0x27fa7b0
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Get().CalculateOriginYieldsFromAttachingResource(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType);
    });
}

// Linux XP2 RVA 0x27f9870
GameCore::FixedPoint Manager::CalculateDestinationYieldFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa810
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateDestinationYieldFromAttachingResource(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9920
void Manager::CalculateDestinationYieldsFromAttachingResource(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType) const {
    // Linux XP2 RVA 0x27fa890
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Get().CalculateDestinationYieldsFromAttachingResource(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType);
    });
}

// Linux XP2 RVA 0x27f9990
GameCore::FixedPoint Manager::CalculateOriginYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa8f0
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateOriginYieldFromPath(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9a30
void Manager::CalculateOriginYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    // Linux XP2 RVA 0x27fa970
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Get().CalculateOriginYieldsFromPath(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9aa0
GameCore::FixedPoint Manager::CalculateDestinationYieldFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fa9d0
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateDestinationYieldFromPath(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9b40
void Manager::CalculateDestinationYieldsFromPath(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields) const {
    // Linux XP2 RVA 0x27faa50
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Get().CalculateDestinationYieldsFromPath(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields);
    });
}

// Linux XP2 RVA 0x27f9bb0
GameCore::FixedPoint Manager::CalculateOriginYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27faab0
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Edit().CalculateOriginYieldFromModifiers(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType, true);
    });
    return result;
}

// Linux XP2 RVA 0x27f9c60
void Manager::CalculateOriginYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield) {
    // Linux XP2 RVA 0x27fab30
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Edit().CalculateOriginYieldsFromModifiers(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType, includeTempRoute, onlyYield);
    });
}

// Linux XP2 RVA 0x27f9cf0
GameCore::FixedPoint Manager::CalculateDestinationYieldFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, YieldTypes yieldType, ResourceTypes resourceType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27faba0
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Edit().CalculateDestinationYieldFromModifiers(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), yieldType, resourceType, true);
    });
    return result;
}

// Linux XP2 RVA 0x27f9da0
void Manager::CalculateDestinationYieldsFromModifiers(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::FixedPointBufferVector* paYields, ResourceTypes resourceType, bool includeTempRoute, YieldTypes onlyYield) {
    // Linux XP2 RVA 0x27fac20
    ExecuteGameCore([=] {
        GameCore::Trade::Manager::Edit().CalculateDestinationYieldsFromModifiers(GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), paYields, resourceType, includeTempRoute, onlyYield);
    });
}

// Linux XP2 RVA 0x27f9e30
GameCore::FixedPoint Manager::CalculateOriginReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fac90
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateOriginReligiousPressureFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), religion);
    });
    return result;
}

// Linux XP2 RVA 0x27f9ed0
GameCore::FixedPoint Manager::CalculateDestinationReligiousPressureFromPotentialRoute(PlayerTypes originCityPlayer, int originCityID, PlayerTypes destinationCityPlayer, int destinationCityID, ReligionTypes religion) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fad10
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateDestinationReligiousPressureFromPotentialRoute(
            GameCore::Player::CityID(originCityPlayer, originCityID), GameCore::Player::CityID(destinationCityPlayer, destinationCityID), religion);
    });
    return result;
}

// Linux XP2 RVA 0x27f9f70
GameCore::FixedPoint Manager::CalculateYieldFromOutgoingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fad90
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateYieldFromOutgoingRoutes(
            GameCore::Player::CityID(originCityPlayer, originCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27fa000
GameCore::FixedPoint Manager::CalculateYieldFromIncomingRoutes(PlayerTypes originCityPlayer, int originCityID, YieldTypes yieldType) const {
    GameCore::FixedPoint result{};
    // Linux XP2 RVA 0x27fadf0
    ExecuteGameCore([=, &result] {
        result = GameCore::Trade::Manager::Get().CalculateYieldFromIncomingRoutes(
            GameCore::Player::CityID(originCityPlayer, originCityID), yieldType);
    });
    return result;
}

// Linux XP2 RVA 0x27f9340
void Manager::Initialize(const GameCore::Trade::Manager*, bool) {}

// Linux XP2 RVA 0x27f9370
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x27f9380
void Manager::Update(const GameCore::Trade::Manager*, bool, bool) {}

} // namespace GameCore::Cache::Trade

namespace GameCore::Cache::Trade {

void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Constants1*) {}

void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Variants1*, bool) {}

Manager::Manager() = default;

Manager::~Manager() = default;

} // namespace GameCore::Cache::Trade
