#pragma once
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
namespace GameCore::Tag {
inline std::vector<unsigned int> Repository::GetTaggedTypes(TagLookupId tagId) const {
    std::vector<unsigned int> results;
    const auto range = GetTagTypeRange(tagId);
    results.reserve(std::get<1>(range) - std::get<0>(range));
    for (auto it = std::get<0>(range); it != std::get<1>(range); ++it) {
        unsigned int type_index = std::get<1>(*it);
        results.emplace_back(std::get<1>(m_Types[type_index]));
    }
    return results;
}
}
namespace GameCore::Tag {
inline std::vector<unsigned int> Repository::GetTaggedTypes(const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return GetTaggedTypes(tagId);
    return {};
}
}
namespace GameCore::Tag {
inline std::vector<unsigned int> Repository::GetTaggedTypesByKind(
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
}
namespace GameCore::Tag {
inline std::vector<unsigned int> Repository::GetTaggedTypesByKind(
    const char* szTagName, const char* szKindName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return GetTaggedTypesByKind(tagId, szKindName);
    return {};
}
}
namespace GameCore::Tag {
inline const char* Repository::GetTagName(TagLookupId tagId) const {
    if (tagId < m_Tags.size())
        return std::get<0>(m_Tags[tagId]).c_str();
    return nullptr;
}
}
namespace GameCore::Tag {
inline std::vector<unsigned int> Repository::GetVocabularyTags(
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
}
namespace GameCore::Tag {
inline const char* Repository::GetTagVocabulary(TagLookupId tagId) const {
    if (tagId < m_Tags.size()) {
        const std::tuple<std::string, unsigned int> tag = m_Tags[tagId];
        const unsigned int vocabIndex = std::get<1>(tag);
        if (vocabIndex != UINT32_MAX)
            return m_Vocabulary[vocabIndex].c_str();
    }
    return nullptr;
}
}
namespace GameCore::Tag {
inline const char* Repository::GetTagVocabulary(const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return GetTagVocabulary(tagId);
    return nullptr;
}
}
namespace GameCore::Tag {
inline Repository::~Repository() = default;
}
namespace GameCore::Tag {
inline bool Repository::HasTag(const char* szType, const char* szTagName) const {
    TagLookupId tagId = 0;
    if (GetTagLookupId(szTagName, tagId))
        return HasTag(szType, tagId);
    return false;
}
}
