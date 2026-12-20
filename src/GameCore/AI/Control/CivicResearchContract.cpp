#include "Serialization/MessageStream.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include "Serialization/Hash.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200c9d0
CivicResearchContract::CivicResearchContract()
    : m_goalCivic("m_goalCivic", m_syncArchive, CivicTypes{-1}),
      m_nextCivic("m_nextCivic", m_syncArchive, CivicTypes{-1}) {}

// Linux XP2 RVA 0x200cac0
GameCore::AI::Control::Handle CivicResearchContract::Initialize(GameCore::CivicTypes goalCivic, int priority, int presentValue, GameCore::PlayerTypes owner) {
    if (goalCivic == CivicTypes{-1}) SetStatus(Simulation::AICities::Progress::CP_INVALID);
    m_goalCivic.edit() = goalCivic;
    SetPresentValue(FixedPoint{presentValue});
    return InitializeBase(owner, UINT32_MAX, priority);
}

// Linux XP2 RVA 0x200cb50
bool CivicResearchContract::Execute(GameCore::AI::CultureAi & controller) {
    controller.IncreasePriority(m_goalCivic.m_value, GetPresentValue());
    return true;
}

// Linux XP2 RVA 0x200cb90
bool CivicResearchContract::Update(const GameCore::AI::CultureAi & controller) {
    using Simulation::AICities::Progress;
    const auto& culture = controller.GetCulture();
    const auto goal = m_goalCivic.m_value;
    if (goal == CivicTypes{-1}) return false;
    if (culture.HasCivic(controller.civicRules(), static_cast<int>(goal))) {
        SetStatus(Progress::CP_COMPLETED);
    } else if (culture.IsProgressingCivic(static_cast<int>(goal))) {
        m_nextCivic.edit() = goal;
        SetStatus(Progress::CP_IN_PROGRESS);
    }
    return true;
}

// Linux XP2 RVA 0x200cc30
bool CivicResearchContract::Validate(const GameCore::AI::CultureAi & controller) const {
    const auto goal = m_goalCivic.m_value;
    return goal != CivicTypes{-1} && !controller.GetCulture().HasCivic(controller.civicRules(), static_cast<int>(goal))
        && GetProgress() != Simulation::AICities::Progress::CP_COMPLETED;
}

// Linux XP2 RVA 0x200cc90
void CivicResearchContract::Read(Serialization::IStream & stream) {
    Contract::Read(stream);
    auto& in = stream.bytes;
    unsigned version;
    Simulation::MessageStream::Read(in, version);
    if (version != 1) throw std::invalid_argument("unsupported XP2 CivicResearchContract version");
    readPayload(in);
}

void CivicResearchContract::loadArchiveFields(Serialization::IStream& stream) {
    Contract::loadArchiveFields(stream);
    readPayload(stream.bytes);
}

void CivicResearchContract::readPayload(std::istream& in) {
    m_goalCivic.edit() = CivicTypes(Serialization::ReadHashToIndex(in, Definitions::GetCivicDefinitions()));
    m_nextCivic.edit() = CivicTypes(Serialization::ReadHashToIndex(in, Definitions::GetCivicDefinitions()));
}

// Linux XP2 RVA 0x200cd10
void CivicResearchContract::Write(Serialization::OStream & stream) const {
    Contract::Write(stream);
    auto& out = stream.bytes;
    Simulation::MessageStream::Write(out, 1u);
    Serialization::WriteIndexToHash(out, unsigned(m_goalCivic.m_value), Definitions::GetCivicDefinitions());
    Serialization::WriteIndexToHash(out, unsigned(m_nextCivic.m_value), Definitions::GetCivicDefinitions());
}

// Linux XP2 RVA 0x200e760
// Linux XP2 RVA 0x200e7a0
CivicResearchContract::~CivicResearchContract() = default;

// Linux XP2 RVA 0x26d16a0
CivicTypes CivicResearchContract::GetCivic() const {
    return m_goalCivic.m_value;
}

} // namespace GameCore::AI::Control
