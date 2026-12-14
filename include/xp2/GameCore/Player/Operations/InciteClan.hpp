#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Player::Operations {

class InciteClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a5fc0
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    virtual xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe, GameCore::PlayerTypes eAgainstPlayer) const;
    // XP2 declaration 0x26a60e0
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a60f0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6230
    virtual ~InciteClan();
};

} // namespace xp2::GameCore::Player::Operations
