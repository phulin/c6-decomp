#include "Types/Vector.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "FixedPointT.inl"
#include "AutoVariable/ToString.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/CityKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffd9d0
AutoVariableString CityKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("City %d %d at %d %d, Region %d, %s capital, Pop %d, last seen %d, religion %d, yields: ",
        m_id.GetOwner(), m_id.GetID(), m_location.x, m_location.y, m_region,
        (m_isCapital ? "Is" : "Is not"), m_population, m_turnsSinceObservation, m_cityReligion);
    text << m_expectedYield;
    text.append("Bldgs: ");
    text << m_hasBuildings;
    text << m_buildingsInProgress;
    text.append("Districts: ");
    text << m_cityDistricts;
    text.append_sprintf("Religion %d, Defenses: ", m_cityReligion);
    for (auto defense = m_cityDefenses.begin(), end = m_cityDefenses.end(); defense != end; ++defense) {
        text.append_sprintf("District %d %d type %d Garrison %3.1f, Outer Def %3.1f, Attack %3.1f ",
                defense->DistrictId.GetOwner(), defense->DistrictId.GetID(), defense->District,
                defense->GarrisonDefense.AsFloat(), defense->OuterDefense.AsFloat(), defense->AttackStrength.AsFloat());
    }
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd980
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CityKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
