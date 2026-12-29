#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/AutoVariable/FAutoVariableTypes.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableBase.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableTypes.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableBase.h"
#include <cstddef>
#include <cstdint>

class AutoVariableString;
class FAutoArchive;
namespace Serialization {
class IStream;
class OStream;
}

// Civ6 VA 0x3c49c18 writes only the vptr. XP2 FAutoVariable starts
// m_owner at 0x08 and gives the signatures and slot order below.
// The table at VA 0x53cc488 has pure entries except debugDump and
// GetReleaseMemSize. Nonvirtual helpers and original access are unresolved.
class FAutoVariableBase {
public:
    FAutoVariableBase();
    static const AutoVariableString& GetEmptyString();
    FAutoVariableBase(const AutoVariableString&, FAutoArchive&);
    FAutoVariableBase(const AutoVariableString&, FAutoArchive&, bool);
    virtual ~FAutoVariableBase() = 0;
    virtual void load(Serialization::IStream&) = 0;
    virtual void loadDelta(Serialization::IStream&) = 0;
    virtual void dummyLoadDelta(Serialization::IStream&) = 0;
    virtual void save(Serialization::OStream&) const = 0;
    virtual void saveDelta(Serialization::OStream&) const = 0;
    virtual void clearDelta() = 0;
    virtual std::uint32_t calculateDataHash() const = 0;
    virtual bool compare(Serialization::IStream&, const AutoVariableCallStack&) const = 0;
    virtual void reset() = 0;
    virtual std::uint64_t GetOwnerID() const = 0;
    virtual const AutoVariableString& name() const = 0;
    virtual void setStackTraceRemark() = 0;
    virtual AutoVariableString debugDump(const AutoVariableCallStack&) const;
    virtual AutoVariableString toString() const = 0;
    virtual std::size_t GetReleaseMemSize() const;
    virtual void SetDeltaDesyncCallback(desyncCallbackFunction) = 0;
};

C6_ASSERT(sizeof(FAutoVariableBase) == 0x08);
