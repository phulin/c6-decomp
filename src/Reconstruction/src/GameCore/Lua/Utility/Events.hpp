#pragma once

#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"

namespace GameCore::Lua::Utility {
bool SendLuaEvent(GameCore::Interfaces::IScriptSystem1*,
                  GameCore::Interfaces::IScriptSystem1::EventTarget, const char*,
                  GameCore::Interfaces::IScriptSystemArgs1*);
}
