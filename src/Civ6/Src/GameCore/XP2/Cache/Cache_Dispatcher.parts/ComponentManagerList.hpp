#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::System::EventStream { class IComponentManager; }

namespace GameCore::Cache {

using ComponentManagerList = std::list<std::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::default_delete<GameCore::Cache::System::EventStream::IComponentManager> >, std::allocator<std::unique_ptr<GameCore::Cache::System::EventStream::IComponentManager, std::default_delete<GameCore::Cache::System::EventStream::IComponentManager> > > >;

} // namespace GameCore::Cache
