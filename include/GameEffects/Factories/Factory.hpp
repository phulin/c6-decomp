#pragma once

#include "c6/initialization/make_hash.hpp"

#include "GameEffects/Memory/Allocator.hpp"

#include <cstdint>
#include <memory>

namespace GameEffects::Factories {

// XP2 folds the success test away when a concrete Initialize always returns true.
template<class Product, class Parameters>
std::shared_ptr<Product> CreateInitialized(const Parameters& parameters) {
    Memory::Allocator<Product> allocator;
    auto product = std::allocate_shared<Product>(allocator);
    if (!product || !product->Initialize(parameters)) return {};
    return product;
}

} // namespace GameEffects::Factories
