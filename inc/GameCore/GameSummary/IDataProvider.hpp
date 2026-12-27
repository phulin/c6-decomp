#pragma once

#include "Libraries.hpp"

namespace GameCore::GameSummary { class Instance; }

namespace GameCore::GameSummary {

class IDataProvider {
public:
    // XP2 declaration 0x2645d00
    // XP2 declaration 0x2645d10
    virtual ~IDataProvider();
    virtual bool Initialize(GameCore::GameSummary::Instance *) = 0;
    virtual void Shutdown() = 0;
    virtual void ProvideData() = 0;
};

} // namespace GameCore::GameSummary
