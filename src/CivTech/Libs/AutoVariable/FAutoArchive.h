#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "CivTech/Libs/AutoVariable/FAutoVariableBase.h"

#include <cstdint>
#include <set>
#include <utility>
#include <vector>

class FAutoVariableBase;
class FGameSyncInterface;
namespace Serialization {
class IStream;
class OStream;
}

// Civ6 vtable VA 0x53cc378 has six pure slots. Their declarations
// follow XP2 FAutoArchiveClassContainerBase and FAutoArchiveClassContainer.
class FAutoArchive {
public:
    FAutoArchive();
    FAutoArchive(const AutoVariableString&, FGameSyncInterface*);
    virtual ~FAutoArchive() = 0;
    virtual const AutoVariableString* getVariableName(const FAutoVariableBase&) const = 0;
    virtual void setVariableName(const FAutoVariableBase&, const AutoVariableString&) = 0;
    virtual AutoVariableString debugDump(const FAutoVariableBase&) const = 0;
    virtual AutoVariableString stackTraceRemark(const FAutoVariableBase&) const = 0;

    // Inline methods retained by XP2 DWARF.
    void touch(FAutoVariableBase&);
    // XP2 declaration 0x1fe9980
    std::uint64_t GetID() const;
    // XP2 declaration 0x1fe5c40
    FAutoArchiveHeader& getHeader();
    // XP2 declaration 0x1fe9950
    FGameSyncInterface* GetGameSyncManager();

    void add(FAutoVariableBase&);
    void remove(FAutoVariableBase&);
    void save(Serialization::OStream&) const;
    void load(Serialization::IStream&);
    void clearDelta();
    void reset();
    void SetID(std::uint64_t);
    void SetDebugFullPayloadDeltaUnion(bool);
    void SetDeltaDesyncCallback(FAutoVariableBase*, desyncCallbackFunction);
    unsigned int getAutoVariableId(FAutoVariableBase*) const;
    void RegisterAutoArchiveInstance();
    void UnregisterAutoArchiveInstance();

    // XP2 FAutoArchiveClassContainerBase searches the variable list.
protected:
    // Civ6 VA 0x3c4598d destructor cleanup names all three containers.
    // 0x3c459c8 tests the registration byte before calling the sync
    // interface. 0x3c45760 constructs the final header. Names and
    // member access are inferred. Nonvirtual methods are partial.
    std::vector<FAutoVariableBase*> variables;                                 // 0x08

private:
    std::vector<std::pair<unsigned int, desyncCallbackFunction>> callbacks;   // 0x20
    std::set<FAutoVariableBase*> dirty;                                       // 0x38
    bool registered;                                                         // 0x50
    FGameSyncInterface* gameSyncManager;                                      // 0x58
    FAutoArchiveHeader header;                                               // 0x60
};

C6_ASSERT(sizeof(FAutoArchive) == 0x90);

inline uint64 FAutoArchiveHeader::GetID() const { return m_id; }

// Linux XP2 RVA 0x1fe5c40
inline FAutoArchiveHeader& FAutoArchive::getHeader() { return header; }

// Linux XP2 RVA 0x1fe5c50
inline void FAutoArchiveHeader::SetPriority(byte priority) { m_priority = priority; }

inline std::uint64_t FAutoArchive::GetID() const { return header.GetID(); }

// FAutoArchive.cpp defines this method for the library. The body is repeated
// here because the compiler must see that it cannot throw to give
// FAutoVariable::compare the same exception table as XP2.
inline FGameSyncInterface* FAutoArchive::GetGameSyncManager() { return gameSyncManager; }

class FAutoArchive;
class FAutoArchiveHeader;
namespace Serialization { class IStream; }

// The host owns the factory. XP2 calls the first two entries of the Civ6
// vtable at 0x53cc430 from 0x290cfc0 and 0x290c5d0 respectively.
class FAutoArchiveFactory {
public:
    using Create = FAutoArchive* (*)(FAutoArchiveHeader&, Serialization::IStream&);
    using Destroy = bool (*)(FAutoArchiveHeader&);

    virtual void RegisterAutoArchiveType(AutoVariableString, Create, Destroy) = 0;
    virtual void UnRegisterAutoArchiveType(AutoVariableString) = 0;
    virtual ~FAutoArchiveFactory();
};

class FGameSyncInterface;

namespace AutoVariable {

// XP2 declaration 0x2824770
FGameSyncInterface * GetSyncManager();

} // namespace AutoVariable

// XP2 inlines the dirty-set update into both edit and prefix increment.
__forceinline void FAutoArchive::touch(FAutoVariableBase& variable) {
    dirty.insert(&variable);
}
