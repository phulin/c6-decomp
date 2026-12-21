#pragma once

#include "GameCore/Utilities/Functions.hpp"
#include "GameEffects/Memory/Allocator.inl"

#include <memory>

namespace GameEffects::Factories {

// XP2 folds the success test away when a concrete Initialize always returns true.
template<class Product, class Reference = std::shared_ptr<Product>, class Parameters>
inline __attribute__((always_inline)) Reference CreateInitialized(const Parameters& parameters) {
    Memory::Allocator<Product> allocator;
    auto product = std::allocate_shared<Product>(allocator);
    if (!product || !product->Product::Initialize(parameters)) return {};
    return product;
}

} // namespace GameEffects::Factories
