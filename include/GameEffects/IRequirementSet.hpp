#pragma once

#include "xp2/types.hpp"

namespace GameEffects {

class IRequirementSet : public std::enable_shared_from_this<IRequirementSet> {
public:
    IRequirementSet();
    virtual ~IRequirementSet();
    virtual bool Initialize(const RequirementSetParameters&) = 0;
};

} // namespace GameEffects
