#pragma once

#include <memory>
#include <vector>

namespace GameCore {

template<class Base>
class StaticRegistry {
public:
    using Types = std::vector<std::unique_ptr<Base>>;

    // Linux XP2 template StaticRegistry.GetTypes
    static Types& GetTypes() {
        static Types ms_types;
        return ms_types;
    }

    // Linux XP2 template StaticRegistry.Register
    template<class Derived>
    static void Register() {
        GetTypes().push_back(std::make_unique<Derived>());
    }
};

} // namespace GameCore
