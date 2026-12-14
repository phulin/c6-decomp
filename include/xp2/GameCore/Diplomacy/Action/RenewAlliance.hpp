#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class RenewAlliance : public GameCore::Diplomacy::Action::Instance {
protected:
    // XP2 declaration 0x290e450
    RenewAlliance(GameCore::Diplomacy::Action::Types::Type eType);
public:
    // XP2 declaration 0x290e470
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    virtual void ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const;
    // XP2 declaration 0x290e4a0
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    virtual void FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap);
    // XP2 declaration 0x290e770
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x290e8e0
    virtual ~RenewAlliance();
private:
    bool m_bState;  // 0x28
};

} // namespace xp2::GameCore::Diplomacy::Action
