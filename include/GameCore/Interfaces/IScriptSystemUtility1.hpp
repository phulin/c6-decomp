#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

struct lua_State;

namespace GameCore::Interfaces {

class IScriptSystemUtility1 : public GameCore::Interfaces::ICvUnknown {
public:
    IScriptSystemUtility1();
    static ::Types::GUID GetInterfaceId();
    virtual void RegisterScriptLibraries(lua_State*) = 0;
};

} // namespace GameCore::Interfaces
