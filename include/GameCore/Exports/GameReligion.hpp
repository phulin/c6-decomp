#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IGameReligion1.hpp"

namespace GameCore::Exports {

class GameReligion : public GameCore::Interfaces::IGameReligion1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    GameReligion(GameCore::Game::Religion * pkGameReligion);
    ~GameReligion();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c88b80
    unsigned int GetReligionsSize() override;
    // XP2 declaration 0x2c88b90
    void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, unsigned int uiBufferSize) override;
    // XP2 declaration 0x2c88ba0
    bool HasBeenFounded(GameCore::ReligionTypes eReligion) const override;
    // XP2 declaration 0x2c88bb0
    bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const override;
    // XP2 declaration 0x2c88bc0
    bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const override;
    // XP2 declaration 0x2c88bd0
    bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const override;
    // XP2 declaration 0x2c88be0
    bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const override;
    // XP2 declaration 0x2c88bf0
    bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Game::Religion * m_pkGameReligion;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
