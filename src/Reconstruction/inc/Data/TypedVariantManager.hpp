#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Reconstruction/inc/Data/VariantManager.hpp"

#include "Reconstruction/inc/Data/VariantManager.hpp"

namespace Data {

class TypedVariant;
class VariantContainer;
enum class VariantContainerTypes : int;
enum class VariantValueType : short;

// Civ6 VA 0x395e230 constructs VariantManager and replaces its vptr.
// Vtable 0x53b3618 inherits the buffer and key methods unchanged.
// XP2 Configuration::Game::Instance stores the next field at 0x80.
// Civ6 0x395ec10 returns the static manager address. XP2 0x2a459a0
// takes its address, while 0x290e440 and 0x2c73ed0 return the reference.
class TypedVariantManager : public VariantManager {
public:
    TypedVariantManager();
    // XP2 0x28e4460 and 0x28e46d0 destroy only the base subobject.
    ~TypedVariantManager() override = default;
    static TypedVariantManager& GetDefault();
    // Civ6 0x395ec00 forwards to TypedVariant::DestroySelf(this).
    void DestroyVariant(TypedVariant&);

    // Civ6 0x395e390 and 0x395ebd0 return the address of the destination.
    // The scalar overloads forward that result. Reference spelling inferred.
    TypedVariant& CreateVariant(TypedVariant&, const bool*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const int*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const unsigned int*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const std::int64_t*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const std::uint64_t*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const float*, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, VariantValueType, const void*, unsigned int, unsigned int, unsigned int);
    TypedVariant& CreateVariant(TypedVariant&, const TypedVariant&);
    TypedVariant& CreateVariant(TypedVariant&, const char*);
    // Civ6 0x395e680. XP2 0x23ae35b uses the returned variant directly.
    VariantContainer* CreateVariantContainer(VariantContainerTypes);
    TypedVariant& CreateVariantMap(TypedVariant&);
    // Civ6 0x395e720 and 0x395e7c0 likewise return the destination.
    TypedVariant& CreateVariantVector(TypedVariant&);
    TypedVariant& CreateVariantVectorMap(TypedVariant&);
};

C6_ASSERT(sizeof(TypedVariantManager) == 0x80);

} // namespace Data
