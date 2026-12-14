#include "GameCore/Definition/Moment.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2202860
void Moment::SetBackgroundTexture(const char* backgroundTexture) {
    if (backgroundTexture) m_BackgroundTexture = backgroundTexture;
    else m_BackgroundTexture.reset();
}

// Linux XP2 RVA 0x22028c0
void Moment::SetCommemorationType(const char* commemorationType) {
    if (commemorationType) m_CommemorationType = commemorationType;
    else m_CommemorationType.reset();
}

// Linux XP2 RVA 0x2202920
void Moment::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x2202940
void Moment::SetIconTexture(const char* iconTexture) {
    if (iconTexture) m_IconTexture = iconTexture;
    else m_IconTexture.reset();
}

// Linux XP2 RVA 0x22029a0
void Moment::SetInstanceDescription(const char* instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.reset();
}

// Linux XP2 RVA 0x2202a10
void Moment::SetMaximumGameEra(const char* maximumGameEra) {
    if (maximumGameEra) m_MaximumGameEra = maximumGameEra;
    else m_MaximumGameEra.reset();
}

// Linux XP2 RVA 0x2202a70
void Moment::SetMinimumGameEra(const char* minimumGameEra) {
    if (minimumGameEra) m_MinimumGameEra = minimumGameEra;
    else m_MinimumGameEra.reset();
}

// Linux XP2 RVA 0x2202ad0
void Moment::SetMomentIllustrationType(const char* momentIllustrationType) {
    if (momentIllustrationType) m_MomentIllustrationType = momentIllustrationType;
    else m_MomentIllustrationType.reset();
}

// Linux XP2 RVA 0x2202b40
void Moment::SetMomentType(const char* momentType) {
    m_MomentType = momentType ? momentType : "";
    m_MomentTypeHash = momentType ? GameCore::Utilities::MakeHash(momentType) : 0;
}

// Linux XP2 RVA 0x2202b80
void Moment::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2202ba0
void Moment::SetObsoleteEra(const char* obsoleteEra) {
    if (obsoleteEra) m_ObsoleteEra = obsoleteEra;
    else m_ObsoleteEra.reset();
}

// Linux XP2 RVA 0x223ed30
Moment::Moment() = default;

// Linux XP2 RVA 0x227df80
// Linux XP2 RVA 0x227e010
Moment::~Moment() = default;

// Linux XP2 RVA 0x231cf40
void Moment::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231cf70
const char* Moment::GetTypeName() const {
    return m_MomentType.c_str();
}

// Linux XP2 RVA 0x242fb40
const char* Moment::GetCommemorationType() const {
    return m_CommemorationType ? m_CommemorationType->c_str() : nullptr;
}

// Linux XP2 RVA 0x2792530
const char* Moment::GetMomentType() const {
    return m_MomentType.c_str();
}

} // namespace GameCore::Definition
