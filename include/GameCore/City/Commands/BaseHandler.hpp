#pragma once

#include "xp2/types.hpp"
#include <cstdint>
#include <memory>

namespace c6 {
struct CityCommand;
struct CityCommandManager;
struct CityCommandResults;
namespace city_command_requests { struct Inputs; struct Request; struct Parameters; }
}

namespace GameCore::City::Commands {

class BaseHandler {
public:
    using Hash = std::uint32_t;
    using Id = std::int32_t;
    using Payload = c6::city_command_requests::Parameters;
    virtual ~BaseHandler();
    BaseHandler();
    void Register(Id);
    [[nodiscard]] Id GetType() const;
    [[nodiscard]] Hash GetHash() const;
    bool MakeRequest(const c6::city_command_requests::Inputs&, c6::city_command_requests::Request&) const;
    virtual std::shared_ptr<Payload> NewParameters() const = 0;
    virtual bool Supported() const = 0;
    virtual bool CanStart(const c6::CityCommandManager&, const c6::CityCommand&, bool, c6::CityCommandResults*) const = 0;
    virtual bool Start(const c6::CityCommandManager&, const c6::CityCommand&) const = 0;
    virtual bool UpdatesBlocking(const c6::CityCommandManager&) const = 0;

    Id type = -1;
    Hash hash;
private:
    // XP2 declaration 0x2819470
    void DeleteAbstract();
};

} // namespace GameCore::City::Commands
