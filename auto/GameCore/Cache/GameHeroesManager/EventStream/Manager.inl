#pragma once
#include "GameCore/Cache/GameHeroesManager/EventStream/Manager.hpp"
#include "GameCore/Cache/GameHeroesManager/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
#include "GameCore/Game/Instance.hpp"
namespace GameCore::Cache::GameHeroesManager::EventStream {
#ifndef _MSC_VER
inline void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Game_HeroesManager_EventStream.cpp"),
        29, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_HEROESMANAGER");
    RegisterEvents();
}
#endif
}
namespace GameCore::Cache::GameHeroesManager::EventStream {
inline const char * Manager::GetName() const {
    return "GameHeroesManager";
}
}
