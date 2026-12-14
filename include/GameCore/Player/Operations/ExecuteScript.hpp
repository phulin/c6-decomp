#pragma once

#include "GameCore/Interfaces/ScriptSystem.hpp"
#include "GameCore/Player/Operations/Manager.hpp"

namespace GameCore::Player::Operations {

class ExecuteScript : public GameCore::Player::Operations::BaseHandler {
public:
    explicit ExecuteScript(Lua::Host&);
    bool CanStart(bool, Simulation::PlayerOperations::Parameters*) const override;
    void Start() override;
    bool MakeRequest(int, const Simulation::PlayerOperations::Parameters&, Request*) const override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    static Simulation::PlayerOperations::Handler Create(Lua::Host& host);
    ~ExecuteScript() override;
protected:
    bool TryScriptCallback(const char*);
private:
    Lua::Host& host;
};

} // namespace GameCore::Player::Operations
