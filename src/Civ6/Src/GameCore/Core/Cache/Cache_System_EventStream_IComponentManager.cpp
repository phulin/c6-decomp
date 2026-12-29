#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/IComponentManager.auto.inl"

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
