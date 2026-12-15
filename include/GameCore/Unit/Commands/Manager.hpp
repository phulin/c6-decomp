#pragma once

#include "GameCore/Game/Component/IInstance.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <vector>

namespace Simulation::UnitCommands { struct Actor; struct Values; }

namespace GameCore::Unit::Commands {

struct BaseHandler;
struct Command;
struct Request;

class Manager : public GameCore::Game::Component::IInstance {
public:
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent();
    Manager();
    ~Manager() override;

    void Initialize(GameCore::Game::IInstance* = nullptr) override;
    void Uninitialize() override;
    virtual void Reset();
    virtual void RegisterCommands();
    virtual void UnregisterCommands();
    virtual void Register(std::unique_ptr<BaseHandler>);
    virtual BaseHandler* GetHandler(std::int32_t);
    virtual const BaseHandler* GetHandler(std::int32_t) const;
    virtual std::int32_t GetHandlerIDFromHash(std::uint32_t) const;
    virtual BaseHandler* GetHandlerFromHash(std::uint32_t);
    virtual const BaseHandler* GetHandlerFromHash(std::uint32_t) const;
    virtual bool MakeRequest(std::uint32_t, const Simulation::UnitCommands::Values&, Request&) const;
    virtual bool MakeParameters(Request&) const;
    virtual bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview = false,
                          Simulation::UnitCommands::Values* = nullptr);
    virtual bool GetResults(const Simulation::UnitCommands::Actor&, const Command&, bool preview = false,
                            Simulation::UnitCommands::Values* = nullptr);
    virtual void Start(Simulation::UnitCommands::Actor&, const Request&);
    virtual void Execute(Simulation::UnitCommands::Actor&, const Request&);
    virtual bool HoldCycling(const Simulation::UnitCommands::Actor&);

    // Missing definitions remain registered, but cannot hold cycling.
    std::map<std::uint32_t, bool> hold_cycling{};

private:
    std::vector<std::unique_ptr<BaseHandler>> handlers;
    std::map<std::uint32_t, std::int32_t> ids;
};

} // namespace GameCore::Unit::Commands
