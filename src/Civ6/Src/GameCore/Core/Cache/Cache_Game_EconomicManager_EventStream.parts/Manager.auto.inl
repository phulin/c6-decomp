#pragma once
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
namespace GameCore::Cache::Game::Economic::EventStream {
#ifndef _MSC_VER
inline void Manager::Initialize() {
    Dispatcher::Register(new (Platform::GetMemBlockType(),
        C6_SRC_CORE_CACHE("Cache_Game_EconomicManager_EventStream.cpp"),
        28, 51, 0) Manager);
    Dispatcher::RegisterEntryType("GAME_ECONOMIC_MANAGER");
    RegisterEvents();
}
#endif
}
namespace GameCore::Cache::Game::Economic::EventStream {
inline const char * Manager::GetName() const {
    return "EconomicManager";
}
}
