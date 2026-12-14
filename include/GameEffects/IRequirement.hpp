#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class IRequirement : public std::enable_shared_from_this<IRequirement> {
public:
    IRequirement();
    virtual ~IRequirement();
    virtual bool Initialize(const RequirementParameters&) = 0;
};

} // namespace GameEffects
