#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"

extern "C" GameCore::Interfaces::IContext1* DllCreateGameContext() {
    return GameCore::Exports::Context::Create();
}

extern "C" void DllDestroyGameContext(GameCore::Interfaces::IContext1* context) {
    GameCore::Exports::Context::Destroy(static_cast<GameCore::Exports::Context*>(context));
}
