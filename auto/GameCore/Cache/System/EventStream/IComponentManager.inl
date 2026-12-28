#pragma once
#include "GameCore/Cache/System/EventStream/IComponentManager.hpp"
namespace GameCore::Cache::System::EventStream {
inline const char * IComponentManager::GetName() const {
    return "Undefined";
}
}
