#pragma once

#include <memory>
#include <vector>

namespace GameCore::GameSummary {

template<class BaseTypeT>
class Registry {
    using Types = std::vector<std::unique_ptr<BaseTypeT>>;

public:
    // Linux XP2 template GameSummary.Registry.Register
    template<class T>
    static void Register() {
        GetTypes().emplace_back(new T());
    }

    // Linux XP2 template GameSummary.Registry.GetTypes
    static Types& GetTypes() {
        static Types ms_types;
        return ms_types;
    }
};

} // namespace GameCore::GameSummary
