#include "GameCore/Cache/System/EventStream/EntryStatus.hpp"
#include "GameCore/Cache/System/EventStream/EntryStatusList.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
#include "au/GameCore/Cache/System/EventStream/IComponentManager.cpp.h"

namespace GameCore::Cache::System::EventStream {



} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f9000
GameCore::Interfaces::ILogFile1 * IComponentManager::GetLogFile() const {
    return GameCore::Cache::Dispatcher::GetLogFile();
}

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f9010
void IComponentManager::GetStatus(GameCore::Cache::System::EventStream::EntryStatusList & kList) const {
    kList.clear();
}

} // namespace GameCore::Cache::System::EventStream
