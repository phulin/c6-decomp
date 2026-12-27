#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/TeamTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class TeamHasHighestScore final : public GameEffects::Requirements::SimpleRequirement {
    using TeamScore = std::tuple<GameCore::TeamTypes, FixedPointT<8> >;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    GameCore::Message::Handle m_OnGameTurnStartedEventHandle;
    GameCore::Message::Handle m_OnGameTurnEndedEventHandle;
public:
    // XP2 declaration 0x2393470
    // XP2 declaration 0x2393520
    virtual ~TeamHasHighestScore();
    // XP2 declaration 0x23932b0
    static const char * GetTypeName();
    // XP2 declaration 0x23932c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23932d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2393540
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2393ad0
    void OnGameTurnIncremented();
    // XP2 declaration 0x23939e0
    void FilterByHighestScore(std::vector<std::tuple<GameCore::TeamTypes, FixedPointT<8> >, std::allocator<std::tuple<GameCore::TeamTypes, FixedPointT<8> > > > & scores);
    // XP2 declaration 0x2393a70
    bool ContainsTeam(std::vector<std::tuple<GameCore::TeamTypes, FixedPointT<8> >, std::allocator<std::tuple<GameCore::TeamTypes, FixedPointT<8> > > > & scores, GameCore::TeamTypes team) const;
};

} // namespace GameEffects::Requirements
