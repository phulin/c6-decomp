#pragma once

#include "XP2/Types.hpp"

#include <string>

struct FAutoArchive;

namespace GameEffects {

class IModifier : public std::enable_shared_from_this<IModifier> {
public:
    IModifier();
    virtual ~IModifier();
    virtual int GetInstanceId() const = 0;
    virtual void SetInstanceId(int) = 0;
    virtual void Activate() = 0;
    virtual void Deactivate() = 0;
    virtual bool IsActivated() const = 0;
    virtual bool WasActivated() const = 0;
    virtual bool GetMetaDataValue(const std::string&, ModifierObjectReference, GameCore::FixedPoint&) const;
    virtual bool GetMetaDataValue(const std::string&, ModifierObjectReference, std::string&) const;
    virtual void Disable() = 0;
    virtual FAutoArchive& GetAutoArchive() = 0;
};

} // namespace GameEffects
