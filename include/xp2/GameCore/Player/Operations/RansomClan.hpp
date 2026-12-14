#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Player::Operations {

class RansomClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a6950
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    virtual xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a6a20
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a6a30
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a6b50
    virtual ~RansomClan();
};

} // namespace xp2::GameCore::Player::Operations
