#pragma once

#include "Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "AutoVariableString.hpp"
#include "byte.hpp"
#include "uint64.hpp"

class FAutoArchiveHeader {
    uint64 m_id;
    AutoVariableString m_typeName;
    byte m_priority;
public:
    FAutoArchiveHeader();
    FAutoArchiveHeader(AutoVariableString);
    void load(::Serialization::IStream &);
    void save(::Serialization::OStream &) const;
    // XP2 declaration 0x1fd0e10
    uint64 GetID() const;
    void SetID(uint64);
    // XP2 declaration 0x1fe5c50
    void SetPriority(byte newPriority);
    byte GetPriority() const;
    const AutoVariableString GetTypeName() const;
    void SetTypeName(AutoVariableString);
    const AutoVariableString GetDebugName() const;
    const AutoVariableString GetDebugID() const;
};
