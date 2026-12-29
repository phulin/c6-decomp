#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player::Operations { struct Request; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class ExecuteScript : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x2b560a0
    ExecuteScript();
    // XP2 declaration 0x2b562d0
    virtual ~ExecuteScript() = default;
    // XP2 declaration 0x2b561d0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2b561e0
    virtual void Start();
    // XP2 declaration 0x2b561f0
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2b56240
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b56250
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2b56260
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // XP2 declaration 0x2b560c0
    bool TryScriptCallback(const char * sCallbackFunctionTypeName);
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations
