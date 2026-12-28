#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f8e50
const char * IComponentManager::GetName() const {
    return "Undefined";
}

} // namespace GameCore::Cache::System::EventStream

namespace GameCore::Cache::System::EventStream {

// Linux XP2 RVA 0x27f9000
GameCore::Interfaces::ILogFile1 * IComponentManager::GetLogFile() const {
    return GameCore::Cache::Dispatcher::GetLogFile();
}

} // namespace GameCore::Cache::System::EventStream
