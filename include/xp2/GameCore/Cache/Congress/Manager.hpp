#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Cache/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Cache::Congress {

class Manager : public GameCore::Cache::Game::Component::IInstance {
public:
    class ReviewItemReturn;
    class Values;
    class WorldCongressInfoCache;
    // XP2 declaration 0x280b650
    static const GameCore::Cache::Congress::Manager & Get();
    // XP2 declaration 0x280b670
    static GameCore::Cache::Congress::Manager & Edit();
    // XP2 declaration 0x280b690
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x280b710
    static GameCore::Cache::Congress::Manager * CreateComponent();
    // XP2 declaration 0x280b780
    Manager();
    // XP2 declaration 0x280b7c0
    // XP2 declaration 0x280b7f0
    virtual ~Manager();
    // XP2 declaration 0x280b810
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x280b820
    virtual void Uninitialize();
    // XP2 declaration 0x280b830
    virtual void Reset();
    // XP2 declaration 0x280b840
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x280b850
    // DWARF: static void Fill(GameCore::Cache::Congress::Manager::Values & kValues, bool bUpdateChildObjects);
    static void Fill(xp2::Type<"GameCore::Cache::Congress::Manager::Values"> & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x280b860
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x280b870
    // DWARF: static void Check(const GameCore::Cache::Congress::Manager::Values & kValues);
    static void Check(const xp2::Type<"GameCore::Cache::Congress::Manager::Values"> & kValues);
    // XP2 declaration 0x280b890
    // DWARF: const GameCore::Cache::Congress::Manager::Values & GetCacheValues() const;
    const xp2::Type<"GameCore::Cache::Congress::Manager::Values"> & GetCacheValues() const;
    // XP2 declaration 0x280b8a0
    // DWARF: GameCore::TurnSegmentTypes GetResolutions(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> > & outputGuys, GameCore::PlayerTypes whichPlayer) const;
    GameCore::TurnSegmentTypes GetResolutions(xp2::Type<"Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> >"> & outputGuys, GameCore::PlayerTypes whichPlayer) const;
    // XP2 declaration 0x280b9b0
    // DWARF: int GetMaxVotesandFavorArray(GameCore::PlayerTypes tPlayer, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & outputCosts) const;
    int GetMaxVotesandFavorArray(GameCore::PlayerTypes tPlayer, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & outputCosts) const;
    // XP2 declaration 0x280ba50
    // DWARF: Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GetPossibleResolutionTargets(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const;
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> GetPossibleResolutionTargets(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280baa0
    // DWARF: Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const;
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280baf0
    // DWARF: Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GetResolutionSummary(GameCore::ResolutionTypes inputType, bool bOld) const;
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> GetResolutionSummary(GameCore::ResolutionTypes inputType, bool bOld) const;
    // XP2 declaration 0x280bdc0
    const char * GetResolutionTypeString(GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280bde0
    GameCore::PlayerTypes GetResolutionWinningPlayer(GameCore::ResolutionTypes inputType) const;
    // XP2 declaration 0x280be10
    // DWARF: GameCore::TurnSegmentTypes GetDiscussions(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > & outputGuys, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & outputSenders, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & outputTargets, GameCore::PlayerTypes whichPlayer, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & iExtraInfo, bool bWantToPropose) const;
    GameCore::TurnSegmentTypes GetDiscussions(xp2::Type<"Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> >"> & outputGuys, xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> & outputSenders, xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> & outputTargets, GameCore::PlayerTypes whichPlayer, xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> & iExtraInfo, bool bWantToPropose) const;
    // XP2 declaration 0x280c210
    int GetTurnsUntilMeeting() const;
    // XP2 declaration 0x280c220
    GameCore::FixedPoint GetTurnPercentage() const;
    // XP2 declaration 0x280c270
    bool IsInSession() const;
    // XP2 declaration 0x280c290
    bool AreResolutionsNew() const;
    // XP2 declaration 0x280c2c0
    // DWARF: void GetReviewItems(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > & vOutputDiscussions, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> > & vDiscussionData, Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> > & vOutputResolutions, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> > & vResolutionsData) const;
    void GetReviewItems(xp2::Type<"Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> >"> & vOutputDiscussions, xp2::Type<"Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> >"> & vDiscussionData, xp2::Type<"Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> >"> & vOutputResolutions, xp2::Type<"Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> >"> & vResolutionsData) const;
    // XP2 declaration 0x280c800
    // DWARF: GameCore::Cache::Congress::Manager::ReviewItemReturn GetSingleReviewItem(GameCore::ResolutionTypes eRes) const;
    xp2::Type<"GameCore::Cache::Congress::Manager::ReviewItemReturn"> GetSingleReviewItem(GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280cb60
    int GetTurnsUntilSpecialMeeting() const;
    // XP2 declaration 0x280cba0
    // DWARF: void GetResolutionFavored(GameCore::ResolutionTypes eRes, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & vFavoredPlayers, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & vDisfavoredPlayers) const;
    void GetResolutionFavored(GameCore::ResolutionTypes eRes, xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> & vFavoredPlayers, xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> & vDisfavoredPlayers) const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"GameCore::Cache::Congress::Manager::Values"> m_kValues;  // 0x18
};

class Manager::ReviewItemReturn {
public:
    // XP2 declaration 0x27ba980
    ~ReviewItemReturn();
    // XP2 declaration 0x280cf70
    ReviewItemReturn();
    // XP2 declaration 0x280d5b0
    ReviewItemReturn(const Manager::ReviewItemReturn &);
    // XP2 declaration 0x280d710
    ReviewItemReturn(Manager::ReviewItemReturn &&);
private:
    xp2::Type<"Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> >"> ePlayer;  // 0x0
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> ResolutionTarget;  // 0x18
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> OptionChosenLabel;  // 0x30
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> OptionChosenDescription;  // 0x48
    xp2::Type<"Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> >"> OptionRejectedDescription;  // 0x60
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> OptionChosen;  // 0x78
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> NumVotes;  // 0x90
};

class Manager::Values {
public:
    // XP2 declaration 0x280cca0
    Values();
    // XP2 declaration 0x280ccb0
    ~Values();
private:
    xp2::Type<"GameCore::Cache::Congress::Manager::WorldCongressInfoCache"> m_vkCurrentCache;  // 0x0
};

class Manager::WorldCongressInfoCache {
public:
    // XP2 declaration 0x280d0d0
    WorldCongressInfoCache();
    // XP2 declaration 0x280d0f0
    ~WorldCongressInfoCache();
private:
    xp2::Type<"GameCore::Congress::Reflection::Constants1"> constantCache;  // 0x0
};

} // namespace xp2::GameCore::Cache::Congress
