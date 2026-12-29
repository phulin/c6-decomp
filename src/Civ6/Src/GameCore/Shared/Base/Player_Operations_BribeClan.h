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

class BribeClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a4720
    BribeClan();
    // XP2 declaration 0x26a4d90
    virtual ~BribeClan() = default;
    // XP2 declaration 0x26a4740
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a49e0
    virtual void Start();
    // XP2 declaration 0x26a4bb0
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a4c00
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a4cc0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a4cd0
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a4ce0
    static GameCore::Player::Operations::BaseHandler * Create();
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations
