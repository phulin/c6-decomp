#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace GameCore::Unit { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player::Operations {

class HireClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a4dc0
    HireClan();
    // XP2 declaration 0x26a58b0
    virtual ~HireClan() = default;
    // XP2 declaration 0x26a4de0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a50a0
    virtual void Start();
    // XP2 declaration 0x26a55d0
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a5620
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a5780
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a5790
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a57a0
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // XP2 declaration 0x26a5390
    const GameCore::Map::Plot::Instance * FindSpawnPlot(const GameCore::Barbarian::Instance & kTribe, GameCore::Unit::Instance * pkUnit) const;
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

} // namespace GameCore::Player::Operations
