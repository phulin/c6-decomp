#include "Data/TypedVariantManager.hpp"
#include "GameCore/Utilities.hpp"

namespace Data {

// Civ6 0x396a2b0, 0x396a350 and 0x3968580
VariantKey VariantManager::RegisterKey(const char* name) {
    const auto key = GameCore::Utilities::GetLazyHasher().CalcString(name, UINT32_MAX);
    names.try_emplace(key, name);
    return key;
}

// The host supplies a shared default registry to XP2.
TypedVariantManager* TypedVariantManager::GetDefault() {
    static TypedVariantManager manager;
    return &manager;
}

} // namespace Data
