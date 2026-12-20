#pragma once

#include "GameCore/Interfaces/ScriptSystem.hpp"
#include "GameCore/SharedParameters.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"

namespace Simulation::Initialization { struct Initializer; }

namespace GameCore::Unit::Operations {

class ExecuteScript : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d9d0c0
    static bool Register(Simulation::UnitOperations::Registry& registry, Lua::Host& host, const Simulation::Initialization::Initializer& game);
    // XP2 declaration 0x2d9d0f0
    static std::unique_ptr<ExecuteScript> Create(Lua::Host& host, const Simulation::Initialization::Initializer& game);
    // XP2 declaration 0x2d9d130
    static GameCore::UnitOperationTypes GetOperationType();
    ExecuteScript(Lua::Host&, const Simulation::Initialization::Initializer&);
    using GameCore::Unit::Operations::BaseHandler::CanStart;
    bool CanStart(const GameCore::Unit::Operations::Manager*, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const;
    bool CanStart(const GameCore::Unit::Operations::Manager& actor, const Simulation::SkipTurn::Operation& order,
                  std::optional<Simulation::PlotCoord> plot, bool preview) const override;
    void Start(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    bool Update(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool CheckComplete(GameCore::Unit::Operations::Manager&, const Node&, Simulation::SkipTurn::ProcessingData&) const override;
    bool TurnStartCheck(GameCore::Unit::Operations::Manager*) const;
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    static std::uint32_t GetOperationHash();
    ~ExecuteScript() override;
    virtual ClassParameters* EditParameters(Simulation::SkipTurn::Parameters*) const;
    virtual const ClassParameters* GetParameters(const Simulation::SkipTurn::Parameters*) const;
protected:
    bool TryScriptCallback(GameCore::Unit::Operations::Manager&, const Node&, const char*) const;
private:
    // Registry lookups return const handlers. XP2 stores these on the handler itself.
    mutable int m_iTurnDuration = 0;
    mutable int m_iTurnsActive = 0;
    Lua::Host& host;
    const Simulation::Initialization::Initializer& game;
};

class ExecuteScript::ClassParameters : public Simulation::SkipTurn::Parameters {
public:
    // XP2 declaration 0x2d9d160
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d9d1b0
    virtual bool Read(Serialization::IStream & loadFrom);
    bool Read(const Lua::Parameters&);
    bool Read(const Simulation::UnitOperations::Arguments&) override;
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    ClassParameters();
    ~ClassParameters() override;
    Lua::Parameters kParameters;
};

} // namespace GameCore::Unit::Operations
