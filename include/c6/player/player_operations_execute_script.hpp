#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::Operations::ExecuteScript
namespace GameCore::Player::Operations {
class ExecuteScript : public GameCore::Player::Operations::BaseHandler {
public:
    // XP2 declaration 0x2b560a0
    ExecuteScript();
    // XP2 declaration 0x2b562d0
    virtual ~ExecuteScript();  // virtual slot 0
    // XP2 declaration 0x2b561d0
    virtual bool CanStart(bool bIsExclusionTest, GameCore::Player::Operations::ResultsType * pkResults) const;  // virtual slot 2
    // XP2 declaration 0x2b561e0
    virtual void Start();  // virtual slot 4
    // XP2 declaration 0x2b561f0
    virtual bool MakeRequest(GameCore::PlayerTypes ePlayer, const GameCore::Player::Operations::ParameterMap & kParameters, GameCore::Player::Operations::Request * pkRequest) const;  // virtual slot 6
    // XP2 declaration 0x2b56240
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 7
    // XP2 declaration 0x2b56250
    virtual bool Read(Serialization::IStream & loadFrom);  // virtual slot 8
    // XP2 declaration 0x2b56260
    static GameCore::Player::Operations::BaseHandler * Create();
protected:
    // XP2 declaration 0x2b560c0
    bool TryScriptCallback(const char * sCallbackFunctionTypeName);
};
}
#endif // XP2 scaffold
