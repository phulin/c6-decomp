#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Core/Cache/Cache_Context_Instance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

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
 inline Instance::~Instance() = default;

} // namespace GameCore::XP2::Cache::Context
