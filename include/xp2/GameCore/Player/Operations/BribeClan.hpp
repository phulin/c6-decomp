#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Player::Operations {

class BribeClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a4c00
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    virtual xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a4cc0
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a4cd0
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a4ce0
    static GameCore::Player::Operations::BaseHandler * Create();
    // XP2 declaration 0x26a4d90
    virtual ~BribeClan();
};

} // namespace xp2::GameCore::Player::Operations
