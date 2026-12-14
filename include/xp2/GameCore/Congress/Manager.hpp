#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Congress {

class Manager : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2c49d80
    static GameCore::Congress::Manager * CreateComponent();
    // XP2 declaration 0x2c4a260
    // XP2 declaration 0x2c4a310
    virtual ~Manager();
    // XP2 declaration 0x2c4d580
    // DWARF: void GetPossibleResolutionTargets<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargets(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const;
    // XP2 declaration 0x2c4d630
    // DWARF: void GetPossibleResolutionTargetsForUI<String::BasicT<String::BasicStringAlloc, ASCII> >(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > & output) const;
    void GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes choosingPlayer, GameCore::ResolutionTypes chosenResolution, xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> & output, xp2::Specialization<"String::BasicT<String::BasicStringAlloc, ASCII>">) const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_WORLD_CONGRESS_LOGGING;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Congress::Manager>"> m_syncArchive;  // 0x18
    xp2::Type<"FAutoVariable<int, GameCore::Congress::Manager>"> m_iAccumulateStartVotes;  // 0xb0
    xp2::Type<"FAutoVariable<int, GameCore::Congress::Manager>"> m_iLastNormalSession;  // 0xc8
    xp2::Type<"FAutoVariable<int, GameCore::Congress::Manager>"> m_iLastSpecialSession;  // 0xe0
    xp2::Type<"FAutoVariable<int, GameCore::Congress::Manager>"> m_iEstablishedTurns;  // 0xf8
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >, GameCore::Congress::Manager>"> m_Resolutions;  // 0x110
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Congress::Resolution, Types::LinearAlloc::Default<1, 0> >, GameCore::Congress::Manager>"> m_ResolutionsForInjection;  // 0x138
    xp2::Type<"FAutoVariable<Types::Vector<GameCore::Congress::Discussion, Types::LinearAlloc::Default<1, 0> >, GameCore::Congress::Manager>"> m_Discussions;  // 0x160
    xp2::Type<"FAutoVariable<GameCore::IndexList<GameCore::Congress::Resolution, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>, &GameCore::Definitions::GetResolutionDefinitions, void>, GameCore::Congress::Manager>"> m_LastResolutionsOfTypes;  // 0x188
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerTurnStart;  // 0x3c8
    xp2::Type<"GameCore::Message::Handle"> m_OnNewPhaseStarted;  // 0x3d8
    xp2::Type<"GameCore::Message::Handle"> m_OnPhaseEnded;  // 0x3e8
};

} // namespace xp2::GameCore::Congress
