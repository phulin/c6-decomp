#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class IModifierDefinition : public std::enable_shared_from_this<IModifierDefinition> {
public:
    IModifierDefinition();
    virtual ~IModifierDefinition();
    virtual const ModifierId& GetId() const = 0;
};

} // namespace GameEffects
