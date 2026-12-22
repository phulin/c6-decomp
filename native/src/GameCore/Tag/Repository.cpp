#include "GameCore/Tag/Repository.hpp"

#include <algorithm>

#include "ASL/StdLib/Lower_bound.inl"
#include "ASL/StdLib/Sort.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "Database/IDatabaseQuery1.hpp"

namespace GameCore::Tag {

// Linux XP2 RVA 0x290dfa0
Repository::~Repository() = default;

// Linux XP2 RVA 0x2d52630
Repository::Repository(::Database::IDatabaseConnection1* database) {
    {
        Database::QueryPtr qCounts(database->Query(
            "select count(*), count(distinct Type) from TypeTags", -1));
        if (qCounts && qCounts->Step()) {
            const int typetagCount = qCounts->GetInt(0);
            const int typeCount = qCounts->GetInt(1);
            m_TypeTags.reserve(typetagCount);
            m_TaggedTypes.reserve(typetagCount);
            m_Types.reserve(typeCount);
            m_TypesByHash.reserve(typeCount);
        }
    }

    {
        Database::QueryPtr qTypes(database->Query(
            "select distinct TypeTags.Type, Types.Hash, Types.Kind from TypeTags inner join Types on TypeTags.Type = Types.Type order by TypeTags.Type",
            -1));
        if (qTypes) {
            ContainerIndex typeIndex = 0;
            while (qTypes->Step()) {
                const char* szType = qTypes->GetText(0);
                TypeHash typeHash = qTypes->GetInt(1);
                const char* szKind = qTypes->GetText(2);
                m_Types.emplace_back(szType, typeHash, szKind);
                m_TypesByHash.emplace_back(typeHash, typeIndex);
                ++typeIndex;
            }
        }
    }
    ASL::StdLib::Sort::sort(m_TypesByHash.begin(), m_TypesByHash.end());

    {
        Database::QueryPtr qVocabularyCount(database->Query(
            "SELECT count(*) from Vocabularies", -1));
        if (qVocabularyCount && qVocabularyCount->Step())
            m_Vocabulary.reserve(qVocabularyCount->GetInt(0));
    }

    {
        Database::QueryPtr qVocabulary(database->Query(
            "SELECT Vocabulary from Vocabularies order by Vocabulary", -1));
        if (qVocabulary) {
            while (qVocabulary->Step()) {
                const char* szVocabulary = qVocabulary->GetText(0);
                m_Vocabulary.emplace_back(szVocabulary);
            }
        }
    }

    {
        Database::QueryPtr qTagCount(database->Query(
            "SELECT count(*) from Tags", -1));
        if (qTagCount && qTagCount->Step())
            m_Tags.reserve(qTagCount->GetInt(0));
    }

    {
        Database::QueryPtr qTags(database->Query(
            "SELECT Tag, Vocabulary from Tags order by Tag", -1));
        if (qTags) {
            while (qTags->Step()) {
                const char* szTag = qTags->GetText(0);
                const char* szVocabulary = qTags->GetText(1);
                if (szTag && szVocabulary) {
                    auto bounds = std::equal_range(
                        m_Vocabulary.begin(), m_Vocabulary.end(), szVocabulary);
                    if (bounds.first != bounds.second) {
                        ContainerIndex index =
                            static_cast<ContainerIndex>(bounds.first - m_Vocabulary.begin());
                        m_Tags.emplace_back(szTag, index);
                    }
                }
            }
        }
    }

    {
        Database::QueryPtr qTypeTags(database->Query(
            "SELECT Type, Tag from TypeTags", -1));
        if (qTypeTags) {
            while (qTypeTags->Step()) {
                const char* szType = qTypeTags->GetText(0);
                const char* szTag = qTypeTags->GetText(1);
                if (szType && szTag) {
                    ContainerIndex type_index;
                    if (GetTypeIndex(szType, type_index)) {
                        ContainerIndex tag_index;
                        if (GetTagIndex(szTag, tag_index)) {
                            m_TypeTags.emplace_back(type_index, tag_index);
                            m_TaggedTypes.emplace_back(tag_index, type_index);
                        }
                    }
                }
            }
        }
    }
    ASL::StdLib::Sort::sort(m_TypeTags.begin(), m_TypeTags.end());
    ASL::StdLib::Sort::sort(m_TaggedTypes.begin(), m_TaggedTypes.end());
}

// Linux XP2 RVA 0x2d52da0
bool Repository::GetTagIndex(const char* szTagName, ContainerIndex& index) const {
    const auto lower = ASL::StdLib::Lower_bound::lower_bound(
        m_Tags.cbegin(), m_Tags.cend(), szTagName,
        // Linux XP2 RVA 0x2d53810
        [](const std::tuple<std::string, unsigned int>& tag, const char* name) {
            return std::get<0>(tag) < name;
        });
    const auto upper = std::upper_bound(
        lower, m_Tags.cend(), szTagName,
        // Linux XP2 RVA 0x2d538a0
        [](const char* name, const std::tuple<std::string, unsigned int>& tag) {
            return name < std::get<0>(tag);
        });
    if (lower == upper)
        return false;
    index = static_cast<ContainerIndex>(lower - m_Tags.cbegin());
    return true;
}

// Linux XP2 RVA 0x2d52d40
bool Repository::GetTypeIndex(const char* szType, ContainerIndex& index) const {
    const auto lower = ASL::StdLib::Lower_bound::lower_bound(
        m_Types.cbegin(), m_Types.cend(), szType,
        // Linux XP2 RVA 0x2d53960
        [](const std::tuple<std::string, unsigned int, std::string>& type, const char* name) {
            return std::get<0>(type) < name;
        });
    const auto upper = std::upper_bound(
        lower, m_Types.cend(), szType,
        // Linux XP2 RVA 0x2d53a00
        [](const char* name, const std::tuple<std::string, unsigned int, std::string>& type) {
            return name < std::get<0>(type);
        });
    if (lower == upper)
        return false;
    index = static_cast<ContainerIndex>(lower - m_Types.cbegin());
    return true;
}

// Linux XP2 RVA 0x2d52e00
std::vector<unsigned int> Repository::GetTaggedTypes(TagLookupId tagId) const {
    std::vector<unsigned int> results;
    const auto range = GetTagTypeRange(tagId);
    results.reserve(std::get<1>(range) - std::get<0>(range));
    for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
        unsigned int type_index = std::get<1>(*it);
        results.emplace_back(std::get<1>(m_Types[type_index]));
    }
    return results;
}

// Linux XP2 RVA 0x2d52f10
std::vector<unsigned int> Repository::GetTaggedTypes(const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return GetTaggedTypes(tagId);
    return {};
}

// Linux XP2 RVA 0x2d52f70
bool Repository::GetTagLookupId(const char* szTagName, TagLookupId& tagId) const {
    return GetTagIndex(szTagName, tagId);
}

// Linux XP2 RVA 0x2d52f80
std::vector<unsigned int> Repository::GetTaggedTypesByKind(
    TagLookupId tagId, const char* szKindName) const {
    std::vector<unsigned int> results;
    const auto range = GetTagTypeRange(tagId);
    results.reserve(std::get<1>(range) - std::get<0>(range));
    for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
        unsigned int type_index = std::get<1>(*it);
        const std::tuple<std::string, unsigned int, std::string>& t = m_Types[type_index];
        if (std::get<2>(t) == szKindName)
            results.emplace_back(std::get<1>(m_Types[type_index]));
    }
    return results;
}

// Linux XP2 RVA 0x2d530b0
std::vector<unsigned int> Repository::GetTaggedTypesByKind(
    const char* szTagName, const char* szKindName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return GetTaggedTypesByKind(tagId, szKindName);
    return {};
}

// Linux XP2 RVA 0x2d53110
std::vector<unsigned int> Repository::GetTypeTags(TypeHash typeHash) const {
    std::vector<unsigned int> results;
    ContainerIndex typeIndex;
    if (GetTypeIndex(typeHash, typeIndex)) {
        const auto range = GetTypeTagRange(typeIndex);
        results.reserve(std::get<1>(range) - std::get<0>(range));
        for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
            unsigned int tag_index = std::get<1>(*it);
            results.emplace_back(tag_index);
        }
    }
    return results;
}

// Linux XP2 RVA 0x2d531d0
bool Repository::GetTypeIndex(TypeHash typeHash, ContainerIndex& index) const {
    const auto typeLower = ASL::StdLib::Lower_bound::lower_bound(
        m_TypesByHash.cbegin(), m_TypesByHash.cend(), typeHash,
        // Linux XP2 RVA 0x2d53a90
        [](const std::tuple<unsigned int, unsigned int>& type, const unsigned int& hash) {
            return std::get<0>(type) < hash;
        });
    const auto typeUpper = std::upper_bound(
        typeLower, m_TypesByHash.cend(), typeHash,
        // Linux XP2 RVA 0x2d53b20
        [](const unsigned int& hash, const std::tuple<unsigned int, unsigned int>& type) {
            return hash < std::get<0>(type);
        });
    if (typeLower == typeUpper)
        return false;
    index = std::get<1>(*typeLower);
    return true;
}

// Linux XP2 RVA 0x2d53230
std::tuple<std::__wrap_iter<const std::tuple<unsigned int, unsigned int>*>,
           std::__wrap_iter<const std::tuple<unsigned int, unsigned int>*> >
Repository::GetTypeTagRange(ContainerIndex typeIndex) const {
    const auto typeLower = ASL::StdLib::Lower_bound::lower_bound(
        m_TypeTags.cbegin(), m_TypeTags.cend(), typeIndex,
        // Linux XP2 RVA 0x2d53ba0
        [](const std::tuple<unsigned int, unsigned int>& typeTag, const unsigned int& index) {
            return std::get<0>(typeTag) < index;
        });
    const auto typeUpper = std::upper_bound(
        typeLower, m_TypeTags.cend(), typeIndex,
        // Linux XP2 RVA 0x2d53c30
        [](const unsigned int& index, const std::tuple<unsigned int, unsigned int>& typeTag) {
            return index < std::get<0>(typeTag);
        });
    return std::make_tuple(typeLower, typeUpper);
}

// Linux XP2 RVA 0x2d52ec0
std::tuple<std::__wrap_iter<const std::tuple<unsigned int, unsigned int>*>,
           std::__wrap_iter<const std::tuple<unsigned int, unsigned int>*> >
Repository::GetTagTypeRange(ContainerIndex tagIndex) const {
    const auto tagLower = ASL::StdLib::Lower_bound::lower_bound(
        m_TaggedTypes.cbegin(), m_TaggedTypes.cend(), tagIndex,
        // Linux XP2 RVA 0x2d53cb0
        [](const std::tuple<unsigned int, unsigned int>& tag, const unsigned int& index) {
            return std::get<0>(tag) < index;
        });
    const auto tagUpper = std::upper_bound(
        tagLower, m_TaggedTypes.cend(), tagIndex,
        // Linux XP2 RVA 0x2d53d40
        [](const unsigned int& index, const std::tuple<unsigned int, unsigned int>& tag) {
            return index < std::get<0>(tag);
        });
    return std::make_tuple(tagLower, tagUpper);
}

// Linux XP2 RVA 0x2d53280
std::vector<unsigned int> Repository::GetTypeTags(const char* szType) const {
    std::vector<unsigned int> results;
    ContainerIndex typeIndex = 0;
    if (GetTypeIndex(szType, typeIndex)) {
        const auto range = GetTypeTagRange(typeIndex);
        results.reserve(std::get<1>(range) - std::get<0>(range));
        for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
            unsigned int tag_index = std::get<1>(*it);
            results.emplace_back(tag_index);
        }
    }
    return results;
}

// Linux XP2 RVA 0x2d53350
const char* Repository::GetTagName(TagLookupId tagId) const {
    if (tagId < m_Tags.size())
        return std::get<0>(m_Tags[tagId]).c_str();
    return nullptr;
}

// Linux XP2 RVA 0x2d53390
bool Repository::HasTag(TypeHash typeHash, TagLookupId tagId) const {
    ContainerIndex typeIndex;
    if (!GetTypeIndex(typeHash, typeIndex))
        return false;
    const auto range = GetTypeTagRange(typeIndex);
    for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
        if (std::get<1>(*it) == tagId)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d533e0
bool Repository::HasTag(TypeHash typeHash, const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return HasTag(typeHash, tagId);
    return false;
}

// Linux XP2 RVA 0x2d53420
bool Repository::HasTag(TypeHash typeHash, const std::string& tagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(tagName.c_str(), tagId))
        return HasTag(typeHash, tagId);
    return false;
}

// Linux XP2 RVA 0x2d53470
bool Repository::HasTag(const char* szType, TagLookupId tagId) const {
    ContainerIndex typeIndex;
    if (!GetTypeIndex(szType, typeIndex))
        return false;
    const auto range = GetTypeTagRange(typeIndex);
    for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
        if (std::get<1>(*it) == tagId)
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2d534c0
bool Repository::HasTag(const char* szType, const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return HasTag(szType, tagId);
    return false;
}

// Linux XP2 RVA 0x2d53510
bool Repository::HasTag(const char* szType, const std::string& tagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(tagName.c_str(), tagId))
        return HasTag(szType, tagId);
    return false;
}

// Linux XP2 RVA 0x2d53560
std::vector<unsigned int> Repository::GetVocabularyTags(
    const char* szVocabularyName) const {
    std::vector<unsigned int> results;
    auto bounds = std::equal_range(
        m_Vocabulary.cbegin(), m_Vocabulary.cend(), szVocabularyName);
    if (bounds.first == bounds.second)
        return results;

    ContainerIndex vocabIndex =
        static_cast<ContainerIndex>(bounds.first - m_Vocabulary.cbegin());
    if (vocabIndex == UINT32_MAX)
        return results;

    unsigned int count = 0;
    for (const auto& tag : m_Tags)
        count += std::get<1>(tag) == vocabIndex;
    results.reserve(count);

    auto it = m_Tags.cbegin();
    if (it != m_Tags.cend()) {
        do {
            if (std::get<1>(*it) == vocabIndex)
                results.emplace_back(static_cast<ContainerIndex>(it - m_Tags.cbegin()));
            ++it;
        } while (it != m_Tags.cend());
    }
    return results;
}

// Linux XP2 RVA 0x2d53670
const char* Repository::GetTagVocabulary(TagLookupId tagId) const {
    if (tagId < m_Tags.size()) {
        const std::tuple<std::string, unsigned int> tag = m_Tags[tagId];
        const unsigned int vocabIndex = std::get<1>(tag);
        if (vocabIndex != UINT32_MAX)
            return m_Vocabulary[vocabIndex].c_str();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2d536f0
const char* Repository::GetTagVocabulary(const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return GetTagVocabulary(tagId);
    return nullptr;
}

} // namespace GameCore::Tag
