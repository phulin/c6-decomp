#pragma once

#include "Libraries.hpp"

namespace GameCore::Barbarian { class Instance; }
namespace GameCore::Player::Operations { struct Request; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/Player/Operations/BaseHandler.hpp"
#include "GameCore/Player/Operations/ParameterMap.hpp"
#include "GameCore/Player/Operations/ResultsType.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Player::Operations {

class InciteClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a5960
    InciteClan();
    // XP2 declaration 0x26a6230
    virtual ~InciteClan() = default;
    // XP2 declaration 0x26a5980
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;
    // XP2 declaration 0x26a5d60
    virtual void Start();
    // XP2 declaration 0x26a5f70
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;
    // XP2 declaration 0x26a5fc0
    virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    // XP2 declaration 0x26a60e0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a60f0
    virtual bool Read(::Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6100
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // XP2 declaration 0x26a5cc0
    GameCore::PlayerTypes GetAgainstPlayer(const GameCore::Barbarian::Instance & kTribe) const;
};

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x26a6230
inline InciteClan::~InciteClan() = default;

} // namespace GameCore::Player::Operations
