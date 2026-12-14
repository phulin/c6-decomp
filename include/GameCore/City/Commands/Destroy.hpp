#pragma once

#include "c6/city_command_requests/city_command_requests.hpp"

namespace GameCore::City::Commands {

class Destroy : public BaseHandler {
public:
    using ClassParameters = c6::city_command_requests::Destroy;
    static void Register(Manager&);
    static std::unique_ptr<Destroy> Create();
    Destroy();
    ~Destroy() override;
    bool Supported() const override { return true; }
    std::shared_ptr<Payload> NewParameters() const override;
    bool UpdatesBlocking(const c6::CityCommandManager&) const override;
    bool CanStart(const c6::CityCommandManager&, const c6::CityCommand&, bool, c6::CityCommandResults*) const override;
    bool Start(const c6::CityCommandManager&, const c6::CityCommand&) const override;
};

namespace XP1 {

class Destroy final : public GameCore::City::Commands::Destroy {
public:
    static std::unique_ptr<Destroy> Create();
    Destroy();
    ~Destroy() override;
    bool CanStart(const c6::CityCommandManager&, const c6::CityCommand&, bool, c6::CityCommandResults*) const override;
    bool Start(const c6::CityCommandManager&, const c6::CityCommand&) const override;
};

} // namespace XP1
} // namespace GameCore::City::Commands
