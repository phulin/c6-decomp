#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetOpenBorders : public GameCore::Diplomacy::Action::Instance {
protected:
    // XP2 declaration 0x290fcb0
    SetOpenBorders(GameCore::Diplomacy::Action::Types::Type eType);
public:
    // XP2 declaration 0x290fcd0
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    virtual void ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const;
    // XP2 declaration 0x290fd00
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    virtual void FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap);
    // XP2 declaration 0x2910000
    static GameCore::Diplomacy::Action::Instance * Create(GameCore::Diplomacy::Action::Types::Type eStatementTypeID);
    // XP2 declaration 0x2910130
    virtual ~SetOpenBorders();
private:
    bool m_bState;  // 0x28
};

} // namespace xp2::GameCore::Diplomacy::Action
