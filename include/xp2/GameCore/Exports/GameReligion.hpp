#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IGameReligion1.hpp"

namespace xp2::GameCore::Exports {

class GameReligion : public GameCore::Interfaces::IGameReligion1 {
public:
    // XP2 declaration 0x2c88ab0
    static void operator delete(void * p);
    // XP2 declaration 0x2c88ac0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c88ad0
    GameReligion(GameCore::Game::Religion * pkGameReligion);
    // XP2 declaration 0x2c88b00
    ~GameReligion();
    // XP2 declaration 0x2c88b10
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c88b70
    virtual void Destroy();
public:
    // XP2 declaration 0x2c88b80
    virtual unsigned int GetReligionsSize();
    // XP2 declaration 0x2c88b90
    virtual void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, unsigned int uiBufferSize);
    // XP2 declaration 0x2c88ba0
    virtual bool HasBeenFounded(GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2c88bb0
    virtual bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c88bc0
    virtual bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2c88bd0
    virtual bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const;
    // XP2 declaration 0x2c88be0
    virtual bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
    // XP2 declaration 0x2c88bf0
    virtual bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const;
protected:
    // XP2 declaration 0x2c88c40
    unsigned int IncrementReference();
    // XP2 declaration 0x2c88c50
    unsigned int DecrementReference();
private:
    GameCore::Game::Religion * m_pkGameReligion;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
