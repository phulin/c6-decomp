#pragma once

#include "XP2/Types.hpp"

namespace GameEffects {

class IRequirementSet : public std::enable_shared_from_this<IRequirementSet> {
public:
    IRequirementSet();
    virtual ~IRequirementSet();
    virtual bool Initialize(const RequirementSetParameters&) = 0;
};

} // namespace GameEffects
