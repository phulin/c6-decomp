#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
namespace GameCore::Cache::Trade {
inline void Manager::Initialize(const GameCore::Trade::Manager*, bool) {}
}
namespace GameCore::Cache::Trade {
inline void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Constants1*) {}
}
namespace GameCore::Cache::Trade {
inline void Manager::Fill(const GameCore::Trade::Manager*, TradeManager::Reflection::Variants1*, bool) {}
}
namespace GameCore::Cache::Trade {
inline void Manager::Update(const GameCore::Trade::Manager*, bool, bool) {}
}
namespace GameCore::Cache::Trade {
inline void Manager::Uninitialize() {}
}
namespace GameCore::Cache::Trade {
inline Manager::Manager() = default;
}
namespace GameCore::Cache::Trade {
inline Manager::~Manager() = default;
}
