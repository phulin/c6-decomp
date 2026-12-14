#pragma once

#include <cstdint>
#include <memory>

namespace GameEffects {
template<class Factory>
struct FactoryRepository {
    static bool Register(auto& factories, std::uint32_t type, const std::shared_ptr<Factory>& factory) {
        return factory && factories.emplace(type, factory).second;
    }
};
} // namespace GameEffects
