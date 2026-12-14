#pragma once

#include "XP2/Types.hpp"
#include <cstdint>
#include <memory>

namespace Simulation {
struct CityCommand;
struct CityCommandManager;
struct CityCommandResults;
namespace CityCommandRequests { struct Inputs; struct Request; struct Parameters; }
}

namespace GameCore::City::Commands {

class BaseHandler {
public:
    using Hash = std::uint32_t;
    using Id = std::int32_t;
    using Payload = Simulation::CityCommandRequests::Parameters;
    virtual ~BaseHandler();
    BaseHandler();
    void Register(Id);
    [[nodiscard]] Id GetType() const;
    [[nodiscard]] Hash GetHash() const;
    bool MakeRequest(const Simulation::CityCommandRequests::Inputs&, Simulation::CityCommandRequests::Request&) const;
    virtual std::shared_ptr<Payload> NewParameters() const = 0;
    virtual bool Supported() const = 0;
    virtual bool CanStart(const Simulation::CityCommandManager&, const Simulation::CityCommand&, bool, Simulation::CityCommandResults*) const = 0;
    virtual bool Start(const Simulation::CityCommandManager&, const Simulation::CityCommand&) const = 0;
    virtual bool UpdatesBlocking(const Simulation::CityCommandManager&) const = 0;

    Id type = -1;
    Hash hash;
private:
    // XP2 declaration 0x2819470
    void DeleteAbstract();
};

} // namespace GameCore::City::Commands
