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
    // XP2 declaration 0x2b56240
    virtual bool Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2b56250
    virtual bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2b56260
    static GameCore::Player::Operations::BaseHandler * Create();
    ~ExecuteScript() override;
protected:
    bool TryScriptCallback(const char*);
private:
    Lua::Host& host;
};

} // namespace GameCore::Player::Operations
