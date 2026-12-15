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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2299d30
    [[nodiscard]] std::int32_t Moment::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x223eee0
    void Moment::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x295be90
    [[nodiscard]] std::uint32_t Moment::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22e6490
    void Moment::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x223eef0
    void Moment::SetEraScore(const std::optional<std::int32_t>& eraScore) { m_EraScore = eraScore; }

    // Linux XP2 RVA 0x2792100
    [[nodiscard]] std::int32_t Moment::GetInterestLevel() const { return m_InterestLevel; }

    // Linux XP2 RVA 0x223ef00
    void Moment::SetInterestLevel(std::int32_t interestLevel) { m_InterestLevel = interestLevel; }

    // Linux XP2 RVA 0x223ef10
    void Moment::SetRepeatTurnCooldown(const std::optional<std::int32_t>& repeatTurnCooldown) { m_RepeatTurnCooldown = repeatTurnCooldown; }

    // Linux XP2 RVA 0x2299d50
    void Moment::SetCommemorationReference(const CommemorationType* commemorationReference) { m_CommemorationReference = commemorationReference; }

    // Linux XP2 RVA 0x2299d80
    void Moment::SetMaximumGameEraReference(const Era* maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }

    // Linux XP2 RVA 0x2299db0
    void Moment::SetMinimumGameEraReference(const Era* minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }

    // Linux XP2 RVA 0x2299de0
    void Moment::SetObsoleteEraReference(const Era* obsoleteEraReference) { m_ObsoleteEraReference = obsoleteEraReference; }

    // Linux XP2 RVA 0x29e12f0
    [[nodiscard]] const char* Moment::GetDescription() const { return m_Description.c_str(); }

    // Linux XP2 RVA 0x29db630
    [[nodiscard]] std::optional<std::int32_t> Moment::GetEraScore() const { return m_EraScore; }

    // Linux XP2 RVA 0x29e12c0
    [[nodiscard]] const char* Moment::GetInstanceDescription() const { return m_InstanceDescription ? m_InstanceDescription->c_str() : nullptr; }

    // Linux XP2 RVA 0x29db680
    [[nodiscard]] const Era* Moment::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }

    // Linux XP2 RVA 0x29db670
    [[nodiscard]] const Era* Moment::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }

    // Linux XP2 RVA 0x295bea0
    [[nodiscard]] const char* Moment::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x29db690
    [[nodiscard]] const Era* Moment::GetObsoleteEraReference() const { return m_ObsoleteEraReference; }

    // Linux XP2 RVA 0x29db6a0
    [[nodiscard]] std::optional<std::int32_t> Moment::GetRepeatTurnCooldown() const { return m_RepeatTurnCooldown; }

    // Linux XP2 RVA 0x22e69c0
    [[nodiscard]] std::uint32_t Moment::GetTypeHash() const { return m_MomentTypeHash; }

}
