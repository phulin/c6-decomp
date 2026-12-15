#include "GameCore/Exports/ScriptSystemUtility.hpp"
#include "GameCore/Messages/Manager.hpp"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92b60
void ScriptSystemUtility::operator delete(void* p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c92b70
void* ScriptSystemUtility::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

} // namespace GameCore::Exports
