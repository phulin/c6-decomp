#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { class Military; }
namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/IDType.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Job.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class MilitaryDefense; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::MilitaryDefense &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::MilitaryDefense &);
}

namespace GameCore::AI {

class MilitaryDefense : public ::Platform::Job {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::MilitaryDefense &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::MilitaryDefense &);
    friend class Military;
public:
    struct Assignment;
private:
    enum class DefenseType : int { INVALID = 0, CITY = 1, CHOKE = 2, NUM_TYPES = 3, };
public:
    struct Assignment {
        GameCore::PlotCoord Location;
        GameCore::IDType AssignedUnit;
        // XP2 declaration 0x214fe20
        Assignment();
    };
private:
    const GameCore::Player::Instance * m_player;
    GameCore::AI::MilitaryDefense::DefenseType m_type;
    GameCore::IDType m_subject;
    int m_desiredNumUnits;
    int m_currentNumUnits;
    ::Types::Vector<GameCore::AI::MilitaryDefense::Assignment, ::Types::LinearAlloc::Default<1, 0> > m_assignments;
public:
    // XP2 declaration 0x2146480
    MilitaryDefense();
    // XP2 declaration 0x21464e0
    MilitaryDefense(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146560
    GameCore::AI::MilitaryDefense & operator=(GameCore::AI::MilitaryDefense && other);
    // XP2 declaration 0x2146610
    // XP2 declaration 0x2146640
    virtual ~MilitaryDefense() = default;
    // XP2 declaration 0x2146660
    void Initialize(const GameCore::City::Instance * city);
    // XP2 declaration 0x21466a0
    void Initialize(const GameCore::Player::Instance * player, GameCore::IDType chokepointRegion);
    // XP2 declaration 0x214f290
    void SetNeededDefenders(int num);
    // XP2 declaration 0x2159a50
    bool IsType(GameCore::AI::MilitaryDefense::DefenseType defType) const;
    // XP2 declaration 0x2159a60
    GameCore::IDType GetId() const;
    // XP2 declaration 0x21466c0
    virtual void Execute(const uint threadId);
};

} // namespace GameCore::AI

namespace Serialization {

// XP2 declaration 0x2145270
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::AI::MilitaryDefense::Assignment & readFrom);
// XP2 declaration 0x21452b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::AI::MilitaryDefense::Assignment & writeTo);

} // namespace Serialization
