#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Context { class Instance; }
namespace GameCore::Game { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::XP2::Context {

class Instance : public GameCore::Context::Instance {
public:
    // XP2 declaration 0x2d769b0
    Instance();
    // XP2 declaration 0x2d76ac0
    virtual void RegisterComponents(uint uiComponentType);
    // XP2 declaration 0x2d76ad0
    virtual ::Types::GUID GetDLLGUID() const;
    // XP2 declaration 0x2d76ae0
    virtual const char * GetDLLVersion() const;
    // XP2 declaration 0x2d76af0
    virtual void GetSerializationVersion(uint * puiMajor, uint * puiMinor, const char ** ppszExtended) const;
protected:
    // XP2 declaration 0x2d769d0
    virtual GameCore::Game::Instance * CreateGame();
    // XP2 declaration 0x2d76a50
    virtual GameCore::Cache::Context::Instance * CreateCacheContext();
};

} // namespace GameCore::XP2::Context
