#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::SharedParameters {

class Instance {
public:
    // XP2 declaration 0x28199e0
    // DWARF: virtual bool Write(Data::TypedVariantMap & kParameters) const;
    virtual bool Write(xp2::Type<"Data::TypedVariantMap"> & kParameters) const;
    // XP2 declaration 0x2d51cd0
    // XP2 declaration 0x2d51fd0
    virtual ~Instance();
private:
    unsigned int uiModifiers;  // 0x8
};

} // namespace xp2::GameCore::SharedParameters
