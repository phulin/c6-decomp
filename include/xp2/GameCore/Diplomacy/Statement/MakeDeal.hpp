#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Statement/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Statement {

class MakeDeal : public GameCore::Diplomacy::Statement::Instance {
public:
    // XP2 declaration 0x291afc0
    // DWARF: virtual bool GetNotificationText(Localization::String & kMessage, Localization::String & kSummary) const;
    virtual bool GetNotificationText(xp2::Type<"Localization::String"> & kMessage, xp2::Type<"Localization::String"> & kSummary) const;
    // XP2 declaration 0x291b2b0
    // XP2 declaration 0x291b2e0
    virtual ~MakeDeal();
private:
    xp2::Type<"Data::TypedVariantVectorMap"> m_kDeal;  // 0x38
    GameCore::Diplomacy::Deal::ProposalAction m_eAction;  // 0x80
    GameCore::Diplomacy::Deal::ProposalAction m_eRespondingToAction;  // 0x84
};

} // namespace xp2::GameCore::Diplomacy::Statement
