#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Context/Instance.hpp"

namespace xp2::GameCore::XP2::Context {

class Instance : public GameCore::Context::Instance {
public:
    // XP2 declaration 0x2d769b0
    Instance();
protected:
    // XP2 declaration 0x2d769d0
    virtual GameCore::Game::Instance * CreateGame();
    // XP2 declaration 0x2d76a50
    virtual GameCore::Cache::Context::Instance * CreateCacheContext();
public:
    // XP2 declaration 0x2d76ad0
    virtual Types::GUID GetDLLGUID() const;
    // XP2 declaration 0x2d76ae0
    virtual const char * GetDLLVersion() const;
    // XP2 declaration 0x2d76af0
    virtual void GetSerializationVersion(unsigned int * puiMajor, unsigned int * puiMinor, const char ** ppszExtended) const;
    // XP2 declaration 0x2d76b50
    virtual ~Instance();
};

} // namespace xp2::GameCore::XP2::Context
