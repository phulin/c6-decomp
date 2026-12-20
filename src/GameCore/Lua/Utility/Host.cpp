#include "GameCore/Context/Globals.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"

namespace GameCore::Lua::Utility {

// Linux XP2 RVA 0x2ce78b0
bool CallHook(Host& host, Interfaces::IScriptSystem1& scripts, const char* name,
              Interfaces::IScriptSystemArgs1* args, bool& value) {
    const bool held = host.GetEngineUtility().HasGameCoreLock();
    if (held) host.GetEngineUtility().ReleaseGameCoreLock();
    const bool called = scripts.CallHook(name, args, value);
    if (held) host.GetEngineUtility().GetGameCoreLock();
    return called;
}

namespace {
template<class Dispatch>
bool dispatchScript(Dispatch dispatch) {
    const bool held = Context::Globals::GetEngineUtility()->HasGameCoreLock();
    if (held) Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    const bool called = dispatch();
    if (held) Context::Globals::GetEngineUtility()->GetGameCoreLock();
    return called;
}
}

// Linux XP2 RVA 0x2ce7930
bool CallProcessor(Interfaces::IScriptSystem1* scripts, const char* name,
                Interfaces::IScriptSystemArgs1* args, ::Data::TypedVariantMap& value) {
    return dispatchScript([&] { return scripts->CallProcessor(name, args, value); });
}

// Linux XP2 RVA 0x2ce79b0
bool CallTestAll(Interfaces::IScriptSystem1* scripts, const char* name,
                Interfaces::IScriptSystemArgs1* args, bool& value) {
    return dispatchScript([&] { return scripts->CallTestAll(name, args, value); });
}

// Linux XP2 RVA 0x2ce7a30
bool CallTestAny(Interfaces::IScriptSystem1* scripts, const char* name,
                Interfaces::IScriptSystemArgs1* args, bool& value) {
    return dispatchScript([&] { return scripts->CallTestAny(name, args, value); });
}

// Linux XP2 RVA 0x2ce7bb0
bool SendLuaEvent(Interfaces::IScriptSystem1* scripts, Interfaces::IScriptSystem1::EventTarget target,
                  const char* name, Interfaces::IScriptSystemArgs1* args) {
    return dispatchScript([&] { return scripts->SendLuaEvent(target, name, args); });
}

} // namespace GameCore::Lua::Utility
