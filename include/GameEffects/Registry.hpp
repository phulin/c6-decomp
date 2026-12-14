#pragma once

#include <memory>
#include <vector>

namespace GameEffects {

template<class BaseTypeT>
class Registry {
    using Type = std::unique_ptr<BaseTypeT>;
    using Types = std::vector<Type>;

public:
    // Linux XP2 template Registry.Register
    template<class T>
    static void Register() {
        GetTypes().emplace_back(new T());
    }

    // Linux XP2 template Registry.GetTypes
    static Types& GetTypes() {
        static Types ms_types;
        return ms_types;
    }
};

} // namespace GameEffects
