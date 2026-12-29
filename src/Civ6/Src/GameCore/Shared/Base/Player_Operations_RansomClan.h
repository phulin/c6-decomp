#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class RansomClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a63a0
    RansomClan();
    // XP2 declaration 0x26a6b50
    virtual ~RansomClan() = default;
    // XP2 declaration 0x26a63c0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a6590
    virtual void Start();
    // XP2 declaration 0x26a6900
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a6950
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a6a20
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a6a30
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6a40
    static GameCore::Player::Operations::BaseHandler * Create();
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations
