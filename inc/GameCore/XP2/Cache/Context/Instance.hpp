#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Context/Instance.hpp"
#include "uint.hpp"

namespace GameCore::XP2::Cache::Context {

class Instance : public GameCore::Cache::Context::Instance {
public:
    // XP2 declaration 0x2d76300
    virtual void RegisterComponents(uint uiParentComponentType);
    virtual ~Instance();
    Instance() = default;
    Instance(const Instance&) = default;
    Instance(Instance&&) = default;
    Instance& operator=(const Instance&) = default;
    Instance& operator=(Instance&&) = default;
};

} // namespace GameCore::XP2::Cache::Context

namespace GameCore::XP2::Cache::Context {

// Linux XP2 RVA 0x2d76570
[[gnu::used]] inline Instance::~Instance() = default;

} // namespace GameCore::XP2::Cache::Context
