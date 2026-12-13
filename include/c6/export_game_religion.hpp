#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameReligion
namespace GameCore::Exports {
class GameReligion : public GameCore::Interfaces::IGameReligion1 {
public:
    // XP2 declaration 0x2c88ad0
    GameReligion(GameCore::Game::Religion * pkGameReligion);
    // XP2 declaration 0x2c88b00
    ~GameReligion();
    // XP2 declaration 0x2c88b10
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c88b80
    virtual uint GetReligionsSize();  // virtual slot 2
    // XP2 declaration 0x2c88b90
    virtual void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, uint uiBufferSize);  // virtual slot 3
    // XP2 declaration 0x2c88ba0
    virtual bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;  // virtual slot 4
    // XP2 declaration 0x2c88bb0
    virtual bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;  // virtual slot 5
    // XP2 declaration 0x2c88bc0
    virtual bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const;  // virtual slot 6
    // XP2 declaration 0x2c88bd0
    virtual bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const;  // virtual slot 7
    // XP2 declaration 0x2c88be0
    virtual bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;  // virtual slot 8
    // XP2 declaration 0x2c88bf0
    virtual bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;  // virtual slot 9
protected:
    GameCore::Game::Religion * m_pkGameReligion;  // offset 0x8
    // XP2 declaration 0x2c88b70
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c88c40
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88c50
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88ab0
    static void operator delete(void * p);
    // XP2 declaration 0x2c88ac0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
