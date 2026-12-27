#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Emergency/Manager.hpp"

namespace GameCore::Cache::Emergency::EventStream {

class ManagerEntry {
public:
    GameCore::Cache::Emergency::Manager::Values m_kVariants;
};

} // namespace GameCore::Cache::Emergency::EventStream
