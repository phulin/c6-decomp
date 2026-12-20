#pragma once

#include <memory>

namespace Types {
template<class K, class V, unsigned N, unsigned Growth, unsigned Flags, template<int, int> class Allocator>
class ArrayMap;
}

namespace Data {

class VariantChangedSignal;
class VariantManager;
class TypedVariant;
struct Variant;
enum class VariantContainerTypes : int;

// Civ6 vtable VA 0x53b3d40. Partial method list. The covariant manager
// accessors require the full manager hierarchy, so slots 4-6 are omitted.
// The declarations after that gap do not establish dispatch offsets.
class VariantContainer {
public:
    VariantContainer();
    virtual ~VariantContainer();
    virtual VariantContainerTypes GetType() const = 0;
    virtual void SetManager(VariantManager*) = 0;
    virtual void SignalKeyValueChanged(unsigned int, const TypedVariant*);
    virtual void SignalKeyValueChanged(unsigned int, const Variant*);
    virtual void BeginChanges();
    virtual void EndChanges();
    virtual bool SetChangedSignalState(bool);
    void SetChangedSignalHandler(std::shared_ptr<VariantChangedSignal>);

private:
    // Civ6 VA 0x39686c0 clears these fields. SignalKeyValueChanged at
    // 0x396a500 forwards to the parent via slot 7 if no signal exists.
    // 0x39686e0 destroys the shared_ptr. SetManager_Base at 0x3968b60
    // writes the manager. Field names and access are inferred.
    VariantContainer* parent;
    std::shared_ptr<VariantChangedSignal> changed;
    VariantManager* manager;
};

static_assert(sizeof(VariantContainer) == 0x28);

} // namespace Data
