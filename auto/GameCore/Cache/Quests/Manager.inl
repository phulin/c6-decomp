#pragma once
#include "GameCore/Cache/Quests/Manager.hpp"
#include "GameCore/Quests/Manager.hpp"
namespace GameCore::Cache::Quests {
inline void Manager::Initialize(const GameCore::Quests::Manager*, bool) {}
}
namespace GameCore::Cache::Quests {
inline void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Constants1*) {}
}
namespace GameCore::Cache::Quests {
inline void Manager::Fill(const GameCore::Quests::Manager*, QuestsManager::Reflection::Variants1*, bool) {}
}
namespace GameCore::Cache::Quests {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Quests {
inline void Manager::Update(const GameCore::Quests::Manager*, bool, bool) {}
}
namespace GameCore::Cache::Quests {
inline Manager::Manager() {}
}
namespace GameCore::Cache::Quests {
inline Manager::~Manager() {}
}
