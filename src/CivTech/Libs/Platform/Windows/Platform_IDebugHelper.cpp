#include "CivTech/Libs/Platform/Common/Platform_IDebugHelper.h"
#include "CivTech/Libs/Platform/Windows/Platform_System.h"

namespace Platform {

static std::atomic<IDebugHelper*> debugHelper{nullptr};

IDebugHelper* GetDebugHelper() {
    auto* helper = debugHelper.load(std::memory_order_relaxed);
    if (!helper) {
        auto get = reinterpret_cast<decltype(&GetDebugHelper)>(GetProcAddress("GetDebugHelperForDLL"));
        if (get) {
            helper = get();
            debugHelper.store(helper, std::memory_order_relaxed);
        } else {
            helper = debugHelper.load(std::memory_order_relaxed);
        }
    }
    return helper;
}

} // namespace Platform
