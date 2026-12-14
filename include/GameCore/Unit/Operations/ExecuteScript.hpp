#pragma once

#include "GameCore/Interfaces/script_system.hpp"
#include "GameCore/SharedParameters/shared_parameters.hpp"
#include "c6/skip_turn/skip_turn.hpp"

namespace c6::initialization { struct Initializer; }

namespace GameCore::Unit::Operations {

class ExecuteScript : public GameCore::Unit::Operations::BaseHandler {
public:
    class ClassParameters;
    // XP2 declaration 0x2d9d0c0
    static void Register();
    // XP2 declaration 0x2d9d0f0
    static GameCore::Unit::Operations::ExecuteScript * Create();
    // XP2 declaration 0x2d9d130
    static GameCore::UnitOperationTypes GetOperationType();
    ExecuteScript(Lua::Host&, const c6::initialization::Initializer&);
    using BaseHandler::CanStart;
    bool CanStart(const c6::skip_turn::Manager*, const c6::skip_turn::Operation&,
                  std::optional<c6::PlotCoord>, bool) const;
    bool CanStart(const c6::skip_turn::Manager& actor, const c6::skip_turn::Operation& order,
                  std::optional<c6::PlotCoord> plot, bool preview) const override {
        return CanStart(&actor, order, plot, preview);
    }
    void Start(c6::skip_turn::Manager&, const Node&, c6::skip_turn::StartData&) const override;
    bool Update(c6::skip_turn::Manager&, const Node&, c6::skip_turn::ProcessingData&) const override;
    bool CheckComplete(c6::skip_turn::Manager&, const Node&, c6::skip_turn::ProcessingData&) const override;
    bool TurnStartCheck(c6::skip_turn::Manager*) const;
    std::shared_ptr<c6::skip_turn::Parameters> MakeParameters() const override;
    static std::uint32_t GetOperationHash();
    ~ExecuteScript() override;
    virtual ClassParameters* EditParameters(c6::skip_turn::Parameters*) const;
    virtual const ClassParameters* GetParameters(const c6::skip_turn::Parameters*) const;
protected:
    bool TryScriptCallback(c6::skip_turn::Manager&, const Node&, const char*) const;
private:
    // Registry lookups return const handlers. XP2 stores these on the handler itself.
    mutable int m_iTurnDuration = 0;
    mutable int m_iTurnsActive = 0;
    Lua::Host& host;
    const c6::initialization::Initializer& game;
};

class ExecuteScript::ClassParameters : public c6::skip_turn::Parameters {
public:
    // XP2 declaration 0x2d9d160
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2d9d1b0
    virtual bool Read(Serialization::IStream & loadFrom);
    bool Read(const Lua::Parameters&);
    bool Read(const c6::unit_operations::Arguments&) override;
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    ClassParameters();
    ~ClassParameters() override;
    Lua::Parameters kParameters;
};

} // namespace GameCore::Unit::Operations
