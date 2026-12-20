#include "GameCore/Lua/Args/Handle.hpp"
#include "GameCore/Interfaces/ScriptSystem.hpp"
#include <stdexcept>

void checkArgsHandle(GameCore::Interfaces::IScriptSystemArgs1* expected) {
    using GameCore::Lua::Args::Handle;
    static_assert(sizeof(Handle) == sizeof(void*));
    {
        Handle args;
        if (args.get() != expected || args.operator->() != expected)
            throw std::logic_error("default argument allocation");
        if (expected) args->Push(-8);
    }
    Handle reserved(0xfedcba98u);
    if (reserved.get() != expected) throw std::logic_error("reserved argument allocation");
}
