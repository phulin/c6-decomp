#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

// Civ6 vtable VA 0x53b3d40. Manager return types inferred.
class VariantContainer {
public:
    VariantContainer();
    virtual ~VariantContainer();
    virtual VariantContainerTypes GetType() const = 0;
    virtual void SetManager(VariantManager*) = 0;
    virtual VariantManager* GetManager();
    virtual const VariantManager* GetManager() const;
    virtual VariantManager* EditManager() const;
    virtual void SignalKeyValueChanged(unsigned int, const TypedVariant*);
    virtual void SignalKeyValueChanged(unsigned int, const Variant*);
    virtual void BeginChanges();
    virtual void EndChanges();
    virtual bool SetChangedSignalState(bool);
    void SetChangedSignalHandler(std::shared_ptr<VariantChangedSignal>);

protected:
    // Civ6 VA 0x3968b60 substitutes the default manager for a null one.
    // Derived constructors and SetManager overrides call it directly.
    void SetManager_Base(VariantManager*);

    // Civ6 VA 0x39686c0 clears these fields. SignalKeyValueChanged at
    // 0x396a500 forwards to the parent via slot 7 if no signal exists.
    // 0x39686e0 destroys the shared_ptr. TypedVariantVector::Clear at
    // 0x3963e50 reads the manager directly. Field names and access are inferred.
    VariantContainer* parent;
    std::shared_ptr<VariantChangedSignal> changed;
    // XP2 0x27bde40 reads the manager directly from the keyed container.
    friend class TypedVariantKeyedContainer;
    VariantManager* manager;
};

C6_ASSERT(sizeof(VariantContainer) == 0x28);

} // namespace Data
