#include "Types/Vector.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Religion.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/ReligionData.inl"
#include "GameCore/Types/Functions.hpp"
#include "au/GameCore/Game/ReligionData.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a15870
ReligionData::ReligionData() : m_eReligion(static_cast<ReligionTypes>(-1)), m_eFounder(PlayerTypes::NO_PLAYER), m_iTurnFounded(-1),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {}

// Linux XP2 RVA 0x2a15920
ReligionData::ReligionData(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes eFounder, bool bPantheon) : m_eReligion(eReligion), m_eFounder(eFounder),
      m_iAnyoneCondemnsFavor(0), m_bCondemnProhibited(false), m_bAutoSpreadsToNewCities(false),
      m_bAwardsEnvoy(false), m_iAwardsEnvoyReligiousPressure(0) {
    m_iTurnFounded = Context::Globals::GetGame()->GetCurrentGameTurn();
}



// Linux XP2 RVA 0x2a15aa0
int ReligionData::HasBelief(GameCore::BeliefTypes eBelief) const {
    const auto index = Types::GetIndex(eBelief);
    for (auto belief : m_Beliefs)
        if (belief == index) return 1;
    return 0;
}

// Linux XP2 RVA 0x2a159f0
String::Basic ReligionData::GetName() const {
    String::Basic name("No Religion");
    if (m_eReligion != ReligionTypes::NO_RELIGION &&
        static_cast<int>(m_eReligion) < static_cast<int>(Definitions::GetReligionDefinitions().GetCount())) {
        const auto& religion = Definitions::GetReligionDefinitions().At(static_cast<uint>(m_eReligion));
        if (religion->IsRequiresCustomName())
            name = m_szCustomName;
        else
            name = religion->GetName();
    }
    return name;
}





















// Linux XP2 RVA 0x2a15b00
AutoVariableString ReligionData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eReligion = %i, m_eFounder = %i, m_iTurnFounded = %i, m_szCustomName = %s, m_iAnyoneCondemnsFavor = %i, m_bCondemnProhibited = %i, m_bAutoSpreadsToNewCities = %i, m_bAwardsEnvoy = %i, m_iAwardsEnvoyReligiousPressure = %i, m_Beliefs = {",
        m_eReligion, m_eFounder, m_iTurnFounded, m_szCustomName.c_str(), m_iAnyoneCondemnsFavor,
        m_bCondemnProhibited, m_bAutoSpreadsToNewCities, m_bAwardsEnvoy,
        m_iAwardsEnvoyReligiousPressure);
    for (auto it = m_Beliefs.begin(); it != m_Beliefs.end(); ++it) {
        if (it != m_Beliefs.begin()) text += ", ";
        text.append_sprintf("%i", *it);
    }
    text += "}";
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x2a17540
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::ReligionData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
