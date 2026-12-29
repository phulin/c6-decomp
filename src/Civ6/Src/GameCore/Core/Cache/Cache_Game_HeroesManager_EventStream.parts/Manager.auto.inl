#pragma once
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager_EventStream.h"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/BlockAllocatorEventStreamNodePolicy.inl"
#include "Civ6/Src/GameCore/Core/Common/Cache_EventStreamNodePolicy.parts/KeyedBlockContainer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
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
