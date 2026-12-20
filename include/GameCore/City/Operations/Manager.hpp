#pragma once

#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "XP2/Types.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <vector>

namespace GameCore::SharedParameters { class Instance; }
namespace GameCore::City { struct Instance; struct BuildQueue; }
namespace GameCore::City::Operations { struct Manager; struct Request; }

namespace Simulation { struct ProductionDiagnostics; struct CityBuildOperation; }

namespace GameCore::Phase { class Processor; }

namespace GameCore::City::Operations {

namespace detail { void StartBaseHandler(const BaseHandler&, GameCore::City::Instance*); }

struct BaseHandler {
    std::int32_t type = -1;
    std::uint32_t hash;

    BaseHandler();
    explicit BaseHandler(std::uint32_t key);
    // XP2 declaration 0x28216a0
    virtual ~BaseHandler();

    [[nodiscard]] virtual std::int32_t GetType() const;
    [[nodiscard]] virtual std::uint32_t GetHash() const;
    virtual bool CanStart(const Simulation::CityBuildOperation&, const GameCore::City::BuildQueue&,
                          const Simulation::BuildRequest&, bool, Simulation::ProductionDiagnostics*) const = 0;
    virtual void Start(GameCore::City::Instance*, const Request&) = 0;
    virtual bool MakeRequest(const Data::TypedVariantMap&, Simulation::BuildRequest&) const;
    virtual bool Write(Serialization::OStream&, const Operation&) const = 0;
    virtual bool Read(Serialization::IStream&, Operation&) = 0;
    virtual GameCore::SharedParameters::Instance * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;
    virtual const GameCore::SharedParameters::Instance * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;
    virtual std::shared_ptr<Simulation::BuildParameters> MakeParameters() const = 0;
    virtual void Register(std::int32_t);
};

struct Request : Simulation::BuildRequest {};

// Linux XP2 RVA 0x28215f0
inline void BaseHandler::Start(GameCore::City::Instance * pkCity, const GameCore::City::Operations::Request &) {
    detail::StartBaseHandler(*this, pkCity);
}

} // namespace GameCore::City::Operations

namespace Simulation {

// A standalone binding represents the standard initialized XP2 registry.
struct CityBuildOperation {
    static const BuildParameters* GetParameters(const GameCore::City::BuildQueueNode*);
    static BuildParameters* EditParameters(GameCore::City::BuildQueueNode*);
    static constexpr std::uint32_t hash = 0x2c0f4a46;
    const GameCore::City::Operations::Manager* manager = nullptr;
    [[nodiscard]] std::int32_t GetOperationType() const;
    static void RegisterBase(GameCore::City::Operations::Manager&);
    [[nodiscard]] static std::shared_ptr<BuildParameters> MakeParameters();
    [[nodiscard]] static const BuildParameters* GetParameters(const GameCore::City::Operations::Operation&);
    [[nodiscard]] static BuildParameters* EditParameters(BuildRequest&);
    static void RegisterXP2(GameCore::City::Operations::Manager&);
    bool MakeBuilding(std::int32_t index, BuildRequest&) const;
    bool MakeBuilding(std::int32_t index, std::int32_t plot, BuildRequest&) const;
    bool MakeUnit(std::int32_t index, BuildRequest&) const;
    bool MakeUnit(std::int32_t index, std::int32_t formation, BuildRequest&) const;
    bool MakeDistrict(std::int32_t index, std::int32_t plot, BuildRequest&) const;
    bool MakeProject(std::int32_t index, BuildRequest&) const;
    bool MakeRequest(const GameCore::City::BuildQueue&, const GameCore::Map::IInstance&, const Data::TypedVariantMap&, BuildRequest&) const;
    [[nodiscard]] bool CanStart(const GameCore::City::BuildQueue&, const BuildRequest&, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanStartBase(const GameCore::City::BuildQueue&, const BuildRequest&, bool preview = false,
        ProductionDiagnostics* = nullptr) const;
    bool Start(GameCore::City::BuildQueue&, const BuildRequest&) const;
    bool StartBase(GameCore::City::BuildQueue&, const BuildRequest&) const;
};

}

namespace GameCore::City::Operations {

// Bound to one city's owner. The return from Add and Start exposes the
// downstream queue result for tests, including failed front checks.
struct Manager : GameCore::Game::Component::IInstance {
    const GameCore::Phase::Processor* turns = nullptr;
    std::int32_t owner = -1;
    bool paused = false;
    const Simulation::CityBuildOperation build{this};

    Manager(const GameCore::Phase::Processor&, std::int32_t owner, bool paused = false);
    Manager();
    Manager(const Manager&) = delete;
    [[nodiscard]] const GameCore::Phase::Processor& Turns() const;
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static std::unique_ptr<Manager> CreateComponent();
    void Initialize(GameCore::Game::IInstance*) override;
    void Uninitialize() override;
    virtual void Reset();
    virtual void RegisterOperations();
    virtual void UnregisterOperations();
    void Register(std::unique_ptr<BaseHandler>);
    virtual void RegisterParameters();
    [[nodiscard]] BaseHandler* GetHandler(std::int32_t);
    [[nodiscard]] const BaseHandler* GetHandler(std::int32_t) const;
    [[nodiscard]] BaseHandler* GetHandlerFromHash(std::uint32_t);
    [[nodiscard]] const BaseHandler* GetHandlerFromHash(std::uint32_t) const;
    [[nodiscard]] std::int32_t GetHandlerIDFromHash(std::uint32_t) const;
    [[nodiscard]] std::uint32_t GetHash(std::int32_t) const;
    bool MakeRequest(std::uint32_t hash, const GameCore::City::BuildQueue&, const GameCore::Map::IInstance&, const Data::TypedVariantMap&, Simulation::BuildRequest&) const;
    bool MakeParameters(Simulation::BuildRequest&) const;
    bool MakeParameters(std::int32_t, Simulation::BuildRequest*) const;
    [[nodiscard]] bool CanStart(const GameCore::City::BuildQueue&, const Simulation::BuildRequest&, bool preview = false,
        Simulation::ProductionDiagnostics* = nullptr) const;
    bool Add(GameCore::City::BuildQueue&, const Simulation::BuildRequest&, Simulation::BuildInsertMode mode);

private:
    std::vector<std::unique_ptr<BaseHandler>> handlers_;
    std::map<std::uint32_t, std::int32_t> types_;

public:
    ~Manager() override;
};

} // namespace GameCore::City::Operations
