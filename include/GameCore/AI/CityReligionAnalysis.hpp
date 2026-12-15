#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class CityReligionAnalysis; }
namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::CityReligionAnalysis&);
IStream& operator>>(IStream&, GameCore::AI::CityReligionAnalysis&);
}

namespace GameCore::AI {

class CityReligionAnalysis {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CityReligionAnalysis&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CityReligionAnalysis&);
public:
    // XP2 declaration 0x2172040
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CityReligionAnalysis();
    ~CityReligionAnalysis();
    CityReligionAnalysis(const GameCore::AI::CityReligionAnalysis &);
    CityReligionAnalysis(GameCore::AI::CityReligionAnalysis &&);
private:
    GameCore::Player::CityID CityId;  // 0x0
    GameCore::PlotCoord Location = GameCore::PlotCoord::Default();  // 0x8
    GameCore::PlotCoord ReachableLocation = GameCore::PlotCoord::Default();  // 0x10
    GameCore::FixedPoint ConversionScore;  // 0x18
    GameCore::FixedPoint StrengthNeededForMajority;  // 0x1c
    bool AlreadyConverted{};  // 0x20
    GameCore::FixedPoint CommittedConversionScore;  // 0x24
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> AssignedUnits;  // 0x28
};

} // namespace GameCore::AI
