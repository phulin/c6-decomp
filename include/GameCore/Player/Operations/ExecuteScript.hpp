#pragma once

#include "GameCore/Interfaces/script_system.hpp"
#include "c6/player_operations/player_operations.hpp"

namespace GameCore::Player::Operations {

class ExecuteScript : public GameCore::Player::Operations::BaseHandler {
public:
    explicit ExecuteScript(Lua::Host&);
    bool CanStart(bool, c6::player_operations::Parameters*) const override;
    void Start() override;
    bool MakeRequest(int, const c6::player_operations::Parameters&, Request*) const override;
    bool Write(std::ostream&) const override;
    bool Read(std::istream&) override;
    static c6::player_operations::Handler Create(Lua::Host& host);
    ~ExecuteScript() override;
protected:
    bool TryScriptCallback(const char*);
private:
    Lua::Host& host;
};

} // namespace GameCore::Player::Operations
