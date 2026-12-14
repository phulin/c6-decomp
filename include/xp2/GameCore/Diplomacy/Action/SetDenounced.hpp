#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Diplomacy/Action/Instance.hpp"

namespace xp2::GameCore::Diplomacy::Action {

class SetDenounced : public GameCore::Diplomacy::Action::Instance {
public:
    // XP2 declaration 0x290f010
    // DWARF: virtual void ToVariants(Data::TypedVariantMap & kMap) const;
    virtual void ToVariants(xp2::Type<"Data::TypedVariantMap"> & kMap) const;
    // XP2 declaration 0x290f040
    // DWARF: virtual void FromVariants(const Data::TypedVariantMap & kMap);
    virtual void FromVariants(const xp2::Type<"Data::TypedVariantMap"> & kMap);
    // XP2 declaration 0x290f390
    virtual ~SetDenounced();
private:
    bool m_bState;  // 0x28
};

} // namespace xp2::GameCore::Diplomacy::Action
