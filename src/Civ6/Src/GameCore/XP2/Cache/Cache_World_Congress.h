#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Instance; }
namespace GameCore::Game { class IInstance; }

#include "Civ6/Src/GameCore/Core/Common/Cache_Game_Component.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_WorldCongress_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Congress {

class Manager : public GameCore::Cache::Game::Component::IInstance {
    struct WorldCongressInfoCache;
    struct Values;
public:
    struct ReviewItemReturn;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    struct WorldCongressInfoCache {
        GameCore::Congress::Reflection::Constants1 constantCache;
    };
    struct Values {
        GameCore::Cache::Congress::Manager::WorldCongressInfoCache m_vkCurrentCache;
    };
public:
    struct ReviewItemReturn {
        ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > ePlayer;
        ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > ResolutionTarget;
        ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > OptionChosenLabel;
        ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > OptionChosenDescription;
        ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > OptionRejectedDescription;
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > OptionChosen;
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > NumVotes;
    };
protected:
    GameCore::Cache::Congress::Manager::Values m_kValues;
public:
    // XP2 declaration 0x280b650
    static const GameCore::Cache::Congress::Manager & Get();
    // XP2 declaration 0x280b670
    static GameCore::Cache::Congress::Manager & Edit();
    // XP2 declaration 0x280b690
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x280b710
    static GameCore::Cache::Congress::Manager * CreateComponent();
    const GameCore::Cache::Game::Instance & GetParent() const;
    GameCore::Cache::Game::Instance & EditParent();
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
    // XP2 declaration 0x280b860
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x280b890
    const GameCore::Cache::Congress::Manager::Values & GetCacheValues() const;
    // XP2 declaration 0x280b850
    static void Fill(GameCore::Cache::Congress::Manager::Values & kValues, bool bUpdateChildObjects);
    // XP2 declaration 0x280b870
    static void Check(const GameCore::Cache::Congress::Manager::Values & kValues);
    // XP2 declaration 0x280c290
    bool AreResolutionsNew() const;
    // XP2 declaration 0x280b8a0
    GameCore::TurnSegmentTypes GetResolutions(::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1, 0> > & outputGuys, GameCore::PlayerTypes whichPlayer) const;
    // XP2 declaration 0x280be10
    GameCore::TurnSegmentTypes GetDiscussions(::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > & outputGuys, ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & outputSenders, ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & outputTargets, GameCore::PlayerTypes whichPlayer, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & iExtraInfo, bool bWantToPropose) const;
    // XP2 declaration 0x280ba50
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > GetPossibleResolutionTargets(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280baa0
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280baf0
    ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > GetResolutionSummary(GameCore::ResolutionTypes inputType, bool bOld) const;
    // XP2 declaration 0x280cba0
    void GetResolutionFavored(GameCore::ResolutionTypes eRes, ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & vFavoredPlayers, ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::Default<1, 0> > & vDisfavoredPlayers) const;
    // XP2 declaration 0x280c2c0
    void GetReviewItems(::Types::Vector<GameCore::DiscussionTypes, ::Types::LinearAlloc::Default<1, 0> > & vOutputDiscussions, ::Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, ::Types::LinearAlloc::Default<1, 0> > & vDiscussionData, ::Types::Vector<GameCore::ResolutionTypes, ::Types::LinearAlloc::Default<1, 0> > & vOutputResolutions, ::Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, ::Types::LinearAlloc::Default<1, 0> > & vResolutionsData) const;
    // XP2 declaration 0x280c800
    GameCore::Cache::Congress::Manager::ReviewItemReturn GetSingleReviewItem(GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280bdc0
    const char * GetResolutionTypeString(GameCore::ResolutionTypes eRes) const;
    // XP2 declaration 0x280bde0
    GameCore::PlayerTypes GetResolutionWinningPlayer(GameCore::ResolutionTypes inputType) const;
    // XP2 declaration 0x280b9b0
    int GetMaxVotesandFavorArray(GameCore::PlayerTypes tPlayer, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & outputCosts) const;
    // XP2 declaration 0x280cb60
    int GetTurnsUntilSpecialMeeting() const;
    // XP2 declaration 0x280c210
    int GetTurnsUntilMeeting() const;
    // XP2 declaration 0x280c220
    GameCore::FixedPoint GetTurnPercentage() const;
    // XP2 declaration 0x280c270
    bool IsInSession() const;
};

} // namespace GameCore::Cache::Congress
