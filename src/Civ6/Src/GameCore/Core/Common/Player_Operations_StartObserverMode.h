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

class StartObserverMode : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x2b5a450
    StartObserverMode();
    // XP2 declaration 0x2b5a600
    virtual ~StartObserverMode() = default;
    // XP2 declaration 0x2b5a470
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x2b5a480
    virtual void Start();
    // XP2 declaration 0x2b5a520
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x2b5a570
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b5a580
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x2b5a590
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    bool TryScriptCallback(const char *);
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations
