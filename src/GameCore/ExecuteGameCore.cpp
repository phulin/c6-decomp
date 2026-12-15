#include "GameCore/ExecuteGameCore.hpp"

namespace GameCore::detail {

void GameCoreLock::lock() {
    if (auto* engine = Context::Globals::GetEngineUtility()) engine->GetGameCoreLock();
    else standalone.lock();
}

void GameCoreLock::unlock() {
    if (auto* engine = Context::Globals::GetEngineUtility()) engine->ReleaseGameCoreLock();
    else standalone.unlock();
}

} // namespace GameCore::detail
