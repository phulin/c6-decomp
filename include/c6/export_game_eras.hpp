#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameEras
namespace GameCore::Exports {
class GameEras : public GameCore::Interfaces::IGameEras1 {
public:
    // XP2 declaration 0x2c881e0
    GameEras(const GameCore::Game::Eras & eras);
    // No separate body
    ~GameEras();
    // XP2 declaration 0x2c88210
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c88280
    virtual int GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const;  // virtual slot 2
    // XP2 declaration 0x2c88290
    virtual bool HasGoldenAge(GameCore::PlayerTypes ePlayer) const;  // virtual slot 3
    // XP2 declaration 0x2c882a0
    virtual bool HasDarkAge(GameCore::PlayerTypes ePlayer) const;  // virtual slot 4
protected:
    // XP2 declaration 0x2c88270
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x8
protected:
    // XP2 declaration 0x2c882d0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c882e0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c881c0
    static void operator delete(void * p);
    // XP2 declaration 0x2c881d0
    static void * operator new(size_t bytes);
    const GameCore::Game::Eras & m_Eras;  // offset 0x10
};
}
#endif // XP2 scaffold
