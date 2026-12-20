#pragma once

#include "Data/VariantManager.hpp"

namespace Data {

// Civ6 VA 0x395e230 constructs VariantManager and replaces its vptr.
// Vtable 0x53b3618 inherits the buffer and key methods unchanged.
// XP2 Configuration::Game::Instance stores the next field at 0x80.
// GetDefault at 0x395ec10 returns the static manager address. Pointer
// spelling is inferred. Variant creation and destruction APIs omitted.
class TypedVariantManager : public VariantManager {
public:
    TypedVariantManager();
    ~TypedVariantManager() override;
    static TypedVariantManager* GetDefault();
};

static_assert(sizeof(TypedVariantManager) == 0x80);

} // namespace Data
