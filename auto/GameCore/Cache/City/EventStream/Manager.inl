#pragma once
#include "GameCore/Cache/City/EventStream/Manager.hpp"
#include "fastdelegate/FastDelegate1.inl"
#include "fastdelegate/FastDelegate3.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Cache/City/Instance.hpp"
#include "GameCore/Cache/City/EventStream/Type.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/City/EventStream/Entry.hpp"
#include "GameCore/Cache/City/Manager.hpp"
#include "GameCore/Cache/CityBuildQueue/EventStream/Manager.hpp"
#include "GameCore/Cache/CityCitizens/EventStream/Manager.hpp"
#include "GameCore/Cache/EventStreamPolicy.hpp"
#include "GameCore/Cache/KeyedBlockContainer.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/Cache/Player/Cities.hpp"
#include "GameCore/Cache/PlayerCulture/EventStream/Manager.hpp"
#include "GameCore/Cache/PlayerTreasury/EventStream/Manager.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Events/CacheEventStreamID.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
namespace GameCore::Cache::City::EventStream {
inline void Manager::PublishDestroy(uint event, const GameCore::Player::ComponentID& id) {
    const auto* city = GameCore::City::CManager::GetCity(id);
    const auto idInStream = Manager::Add(Command::DESTROY, city, false);
    GameCore::Context::Globals::GetEngineUtility()->SendCacheUpdate(
        event, GameCore::Events::CacheEventStreamID(0xe431107f, idInStream));
}
}
inline void GameCore::Cache::City::EventStream::Manager::UnregisterEvents() {
}
