#pragma once

#include "Libraries.hpp"

namespace GameCore::Congress { class ResolutionTarget; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ResolutionTypes.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/StaticArray.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::Congress { class Resolution; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Congress::Resolution &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Congress::Resolution &);
}

namespace GameCore::Congress {

class Resolution {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Congress::Resolution &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Congress::Resolution &);
    template<class MethodT0>
    using PossibleResolutionVector = ::Types::Vector<MethodT0, ::Types::LinearAlloc::Default<1, 0> >;
    GameCore::ResolutionTypes eResolution;
    ::Types::StaticArray<int, 64> iSelectedOption;
    ::Types::StaticArray<int, 64> iPlayerVotes;
    GameCore::PlayerTypes eWinningPlayer;
    std::shared_ptr<GameCore::Congress::ResolutionTarget> m_target;
public:
    // XP2 declaration 0x2c56520
    Resolution();
    // XP2 declaration 0x2c565d0
    Resolution(GameCore::ResolutionTypes resolution);
    // XP2 declaration 0x2c566d0
    void Copy(const GameCore::Congress::Resolution & otherResolution);
    // XP2 declaration 0x2c58360
    void Reset(bool forBidding);
    // XP2 declaration 0x204bb50
    GameCore::ResolutionTypes GetResolutionType() const;
    // XP2 declaration 0x280cd40
    int GetSelectedOption() const;
    // XP2 declaration 0x280d040
    int GetSelectedOption(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x280cdf0
    GameCore::PlayerTypes GetWinningPlayer() const;
    // XP2 declaration 0x2c56780
    void LogVotes(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c56820
    void LogBids(GameCore::Interfaces::ILogFile1 * log, GameCore::PlayerTypes player, int numVotes);
    // XP2 declaration 0x2c568c0
    void LogOptionsChosen(GameCore::PlayerTypes player, int option, int target);
    // XP2 declaration 0x2c56970
    void FindResolutionOptions();
    // XP2 declaration 0x2c56cf0
    int GetPlayerVotes(GameCore::PlayerTypes voter) const;
    // XP2 declaration 0x2c56d10
    bool SetPlayerVotes(GameCore::PlayerTypes voter, int newVotes);
    // XP2 declaration 0x2c56d40
    int GetTotalVotes() const;
    // XP2 declaration 0x2c56d90
    GameCore::PlayerTypes CalculateWinningPlayer();
    // XP2 declaration 0x2907860
    const char * GetResolutionTypeString() const;
    // XP2 declaration 0x2c4f950
    ::String::Basic GetTargetTypeString() const;
    // XP2 declaration 0x280cdc0
    ::String::Basic GetTargetStringForUI() const;
    // XP2 declaration 0x2c583c0
    bool DidPlayerChooseWinningTarget(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x2c58440
    void GetResolutionTargetsForUI(GameCore::PlayerTypes player, ::Types::Vector<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, ::Types::LinearAlloc::Default<1, 0> > & output) const;
    // XP2 declaration 0x2c58460
    void GetChosenTargetsForUI(::Types::StaticArray<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, 64> & output) const;
    // XP2 declaration 0x2c58340
    bool IsVotingAllowed() const;
    // XP2 declaration 0x2c58350
    bool IsBiddingAllowed() const;
private:
    // XP2 declaration 0x2c55c90
    void InitializeTarget(uint targetHash);
public:
    // XP2 declaration 0x204bb00
    // XP2 declaration 0x204c170
    // XP2 declaration 0x204c660
    // XP2 declaration 0x204c9b0
    // XP2 declaration 0x204cf70
    // XP2 declaration 0x204d530
    // XP2 declaration 0x204da20
    // XP2 declaration 0x204df70
    // XP2 declaration 0x204e2c0
    // XP2 declaration 0x204e880
    // XP2 declaration 0x204ee40
    // XP2 declaration 0x204f400
    // XP2 declaration 0x204f9b0
    // XP2 declaration 0x204ffe0
    // XP2 declaration 0x2050560
    // XP2 declaration 0x2050c90
    // XP2 declaration 0x2c58420
    template<class MethodT0>
    void GetResolutionTargets(GameCore::PlayerTypes player, GameCore::Congress::Resolution::PossibleResolutionVector<MethodT0> & output) const;
    // XP2 declaration 0x204be50
    // XP2 declaration 0x204c430
    // XP2 declaration 0x204c6b0
    // XP2 declaration 0x204cc70
    // XP2 declaration 0x204d230
    // XP2 declaration 0x204d7f0
    // XP2 declaration 0x204dd40
    // XP2 declaration 0x204dfc0
    // XP2 declaration 0x204e580
    // XP2 declaration 0x204eb40
    // XP2 declaration 0x204f100
    // XP2 declaration 0x204f6c0
    // XP2 declaration 0x204fc70
    // XP2 declaration 0x2050260
    // XP2 declaration 0x2050820
    // XP2 declaration 0x2050f50
    template<class MethodT0>
    void SubmitTargetAndOption(GameCore::PlayerTypes ePlayer, const MethodT0 & target, int option);
};

} // namespace GameCore::Congress
