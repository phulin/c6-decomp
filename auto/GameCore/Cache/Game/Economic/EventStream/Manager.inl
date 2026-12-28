#pragma once
#include "GameCore/Cache/Game/Economic/EventStream/Manager.hpp"
#include "GameCore/Cache/Game/Economic/EventStream/Entry.hpp"
#include "GameCore/Cache/BlockAllocatorEventStreamNodePolicy.inl"
#include "GameCore/Cache/KeyedBlockContainer.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Events/CacheEventData.hpp"
#include "GameCore/Events/EventData1.hpp"
namespace GameCore::Cache::Game::Economic::EventStream {
inline void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager_EventStream.cpp",
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ECONOMIC_MANAGER");
    RegisterEvents();
}
}
namespace GameCore::Cache::Game::Economic::EventStream {
inline const char * Manager::GetName() const {
    return "EconomicManager";
}
}
