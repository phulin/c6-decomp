#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Player/Operations/BaseHandler.hpp"

namespace xp2::GameCore::Player::Operations {

class HireClan : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x26a5620
    // DWARF: virtual Localization::String GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    virtual xp2::Type<"Localization::String"> GetOperationHelpText(const GameCore::Barbarian::Instance & kTribe) const;
    // XP2 declaration 0x26a5780
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x26a5790
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x26a58b0
    virtual ~HireClan();
};

} // namespace xp2::GameCore::Player::Operations
