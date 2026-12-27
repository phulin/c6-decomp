#pragma once

#include "Libraries.hpp"

#include "GameCore/RandomEventSeverityTypes.hpp"

namespace GameCore::Map::Feature {

class IVolcano {
public:
    // XP2 declaration 0x2dd9c20
    // XP2 declaration 0x2dd9c30
    virtual ~IVolcano() = default;
    virtual bool IsNaturalWonder() const = 0;
    virtual bool IsActive() const = 0;
    virtual bool IsErupting(GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual int GetEruptions(GameCore::RandomEventSeverityTypes) const = 0;
};

} // namespace GameCore::Map::Feature
