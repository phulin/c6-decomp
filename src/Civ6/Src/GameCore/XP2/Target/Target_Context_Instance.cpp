#include "Civ6/Src/GameCore/XP2/Target/Target_Cache_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "au/GameCore/XP2/Context/Instance.cpp.h"

namespace GameCore::XP2::Context {

// Linux XP2 RVA 0x3c00658
Types::GUID CIV6_DLL_GUID = {0x347ab2c4, 0x678f, 0x4ae1, {0xbc, 0xc5, 0x21, 0x1f, 0xb7, 0xa5, 0x3a, 0xb2}};
// Linux XP2 RVA 0x3c00668
const char* CIV6_DLL_VERSION = "1.0.0";
// Linux XP2 RVA 0x3c00670
uint CIV6_SERIALIZATION_MAJOR_VERSION = 1;
// Linux XP2 RVA 0x3c07d10
uint CIV6_SERIALIZATION_MINOR_VERSION = 0;
// Linux XP2 RVA 0x3c00678
const char* CIV6_SERIALIZATION_EXTENDED_VERSION_INFO = "";

constexpr const char* source =
    C6_SRC_XP2_TARGET("Target_Context_Instance.cpp");

// Linux XP2 RVA 0x2d769d0
GameCore::Game::Instance* Instance::CreateGame() {
    return new (Platform::GetMemBlockType(), source, 0x2b, 0x33, 0)
        GameCore::XP2::Game::Instance(this);
}

// Linux XP2 RVA 0x2d76ad0
Types::GUID Instance::GetDLLGUID() const { return CIV6_DLL_GUID; }

// Linux XP2 RVA 0x2d76ae0
const char* Instance::GetDLLVersion() const { return CIV6_DLL_VERSION; }

// Linux XP2 RVA 0x2d76af0
void Instance::GetSerializationVersion(uint* major, uint* minor, const char** extended) const {
    if (major) *major = CIV6_SERIALIZATION_MAJOR_VERSION;
    if (minor) *minor = CIV6_SERIALIZATION_MINOR_VERSION;
    if (extended) *extended = CIV6_SERIALIZATION_EXTENDED_VERSION_INFO;
}

// Linux XP2 RVA 0x2d76ac0
void GameCore::XP2::Context::Instance::RegisterComponents(uint) {}

// Linux XP2 RVA 0x2d76a50
GameCore::Cache::Context::Instance * Instance::CreateCacheContext() {
    return new (Platform::GetMemBlockType(), source, 0x32, 0x33, 0)
        GameCore::XP2::Cache::Context::Instance();
}

} // namespace GameCore::XP2::Context

namespace GameCore::XP2::Context {
Instance::Instance() {}
}
