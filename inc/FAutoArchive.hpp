#pragma once

#include "Libraries.hpp"

#include "FAutoArchiveHeader.hpp"
#include "desyncCallbackFunction.hpp"

#include "FAutoArchiveHeader.hpp"
#include "desyncCallbackFunction.hpp"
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

static_assert(sizeof(FAutoArchive) == 0x90);

