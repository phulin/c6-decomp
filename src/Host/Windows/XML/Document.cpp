#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/HeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/XML/Document.hpp"
#include "Host/Windows/XML/Element.hpp"
#include "Host/Windows/XML/Tree.hpp"
#include <cstdlib>

namespace Platform {
long strtol(const char*, char**, int);
}

static size_t CountNodes(const rapidxml::xml_node<char>* node, int depth) {
    size_t count = 0;
    if (depth == -1 || depth > 0) {
        for (auto n = node->first; n; n = n->next) {
            ++count;
            count += CountNodes(n, depth - 1);
        }
    }
    return count;
}

namespace XML {

Attribute::Attribute() : m_pAttribute(nullptr) {}
Attribute::~Attribute() {}
Element::Element() : m_pNode(nullptr) {}
Element::~Element() {}

size_t Element::GetAttributeCount() const {
    size_t count = 0;
    if (m_pNode)
        for (auto a = m_pNode->first_attribute; a; a = a->parent ? a->next : nullptr) ++count;
    return count;
}

size_t Element::GetChildCount(int depth) const {
    if (m_pNode) return CountNodes(m_pNode, depth);
    return 0;
}

bool Attribute::GetNextAttribute(Attribute& out) const {
    if (!m_pAttribute || !m_pAttribute->parent) return false;
    auto next = m_pAttribute->next;
    if (!next) return false;
    out.m_pAttribute = next;
    return true;
}

bool Element::GetFirstAttribute(Attribute& out) const {
    if (m_pNode) {
        if (auto result = m_pNode->first_attribute) {
            out.m_pAttribute = result;
            return true;
        }
    }
    return false;
}

bool Element::GetFirstAttribute(Attribute& out, const char* name, size_t size) const {
    if (m_pNode) {
        if (auto result = rapidxml::find_named(m_pNode->first_attribute, name, size)) {
            out.m_pAttribute = result;
            return true;
        }
    }
    return false;
}

bool Element::GetFirstChild(Element& out) const {
    if (m_pNode) {
        if (auto result = m_pNode->first) {
            out.m_pNode = result;
            return true;
        }
    }
    return false;
}

bool Element::GetFirstChild(Element& out, const char* name, size_t size) const {
    if (m_pNode) {
        if (auto result = rapidxml::find_named(m_pNode->first, name, size)) {
            out.m_pNode = result;
            return true;
        }
    }
    return false;
}

bool Element::GetNextSibling(Element& out) const {
    if (m_pNode) {
        if (auto result = m_pNode->next) {
            out.m_pNode = result;
            return true;
        }
    }
    return false;
}

bool Element::GetNextSibling(Element& out, const char* name, size_t size) const {
    if (m_pNode) {
        if (auto result = rapidxml::find_named(m_pNode->next, name, size)) {
            out.m_pNode = result;
            return true;
        }
    }
    return false;
}

bool Attribute::InternalGetName(const char*& text, size_t& size) const {
    if (m_pAttribute) {
        text = m_pAttribute->get_name();
        size = m_pAttribute->get_name_size();
        return true;
    }
    return false;
}

bool Attribute::InternalSetName(const char* text, size_t size) {
    if (m_pAttribute) {
        if (auto doc = m_pAttribute->document()) {
            auto copy = doc->allocate_string(text, size);
            auto node = m_pAttribute;
            node->name = copy;
            node->name_size = size;
            return true;
        }
    }
    return false;
}

bool Attribute::InternalGetValue(const char*& text, size_t& size) const {
    if (m_pAttribute) {
        text = m_pAttribute->get_value();
        size = m_pAttribute->get_value_size();
        return true;
    }
    return false;
}

bool Attribute::InternalSetValue(const char* text, size_t size) {
    if (m_pAttribute) {
        if (auto doc = m_pAttribute->document()) {
            auto copy = doc->allocate_string(text, size);
            auto node = m_pAttribute;
            node->value = copy;
            node->value_size = size;
            return true;
        }
    }
    return false;
}

bool Element::InternalGetName(const char*& text, size_t& size) const {
    if (m_pNode) {
        text = m_pNode->get_name();
        size = m_pNode->get_name_size();
        return true;
    }
    return false;
}

bool Element::InternalSetName(const char* text, size_t size) {
    if (m_pNode) {
        if (auto doc = m_pNode->document()) {
            auto copy = doc->allocate_string(text, size);
            auto node = m_pNode;
            node->name = copy;
            node->name_size = size;
            return true;
        }
    }
    return false;
}

bool Element::InternalGetValue(const char*& text, size_t& size) const {
    if (m_pNode) {
        text = m_pNode->get_value();
        size = m_pNode->get_value_size();
        return true;
    }
    return false;
}

bool Element::InternalSetValue(const char* text, size_t size) {
    if (m_pNode) {
        if (auto doc = m_pNode->document()) {
            auto copy = doc->allocate_string(text, size);
            auto node = m_pNode;
            node->value = copy;
            node->value_size = size;
            return true;
        }
    }
    return false;
}

bool NVPair::GetName(const char*& text, size_t& size) const {
    return InternalGetName(text, size);
}

bool NVPair::GetNameUtf8(const char*& text, size_t& size) const {
    InternalGetName(text, size);
    return true;
}

static bool IsAscii(const char* text, size_t size) {
    for (auto p = text; p != text + size; ++p)
        if (*p < 0) return false;
    return true;
}

bool NVPair::GetNameA(const char*& text, size_t& size) const {
    const char* name = nullptr;
    size_t length;
    GetNameUtf8(name, length);
    if (!name) return false;
    if (!IsAscii(name, length)) return false;
    text = name;
    size = length;
    return true;
}

bool NVPair::GetValA(const char*& text, size_t& size) const {
    const char* value;
    size_t length;
    if (!InternalGetValue(value, length)) return false;
    if (!IsAscii(value, length)) return false;
    text = value;
    size = length;
    return true;
}

bool NVPair::GetVal(int& out) const {
    const char* value;
    size_t length;
    if (GetValA(value, length)) {
        out = Platform::strtol(value, nullptr, 10);
        return true;
    }
    return false;
}

bool NVPair::GetVal(bool& out) const {
    const char* value;
    size_t length;
    if (!GetValA(value, length) || !length) return false;
    if (*value == 'T' || *value == 't') out = true;
    else if (*value == 'F' || *value == 'f') out = false;
    else {
        int number = std::atoi(value);
        if (number > 0) out = true;
        else if (number == 0) out = false;
        else return false;
    }
    return true;
}

static Platform::HeapAllocator<6, 0> g_xmlAllocator;

Document::ParseResult::~ParseResult() = default;

void Document::ParseResult::Clear() {
    m_bError = false;
    m_nLine = m_nColumn = 0;
    m_szError.Empty();
}

Document::Document() : m_kBuffer(&g_xmlAllocator, 0), m_kParseResult{false, {}, 0, 0} {
    using Tree = rapidxml::xml_document<char>;
    m_pDocument = new (g_xmlAllocator.Allocate(sizeof(Tree), 16)) Tree();
    m_pDocument->set_context(this);
    m_pDocument->set_allocator(RapidXmlAllocate, RapidXmlDeallocate);
    m_pText = nullptr;
}

Document::~Document() {
    m_pDocument->~xml_document();
    m_kBuffer.m_pAlloc->Free(m_pDocument);
}

void* Document::RapidXmlAllocate(size_t size, void* context) {
    return static_cast<Document*>(context)->m_kBuffer.m_pAlloc->Allocate(size, 16);
}

void Document::RapidXmlDeallocate(void* p, void* context) {
    static_cast<Document*>(context)->m_kBuffer.m_pAlloc->Free(p);
}

bool Document::Parse(char* text) {
    m_kParseResult.Clear();
    if (!text) {
        m_kParseResult.m_bError = true;
        return false;
    }
    m_pText = text;
    bool ok = m_pDocument->parse<rapidxml::default_flags | rapidxml::no_data_nodes>(text);
    m_pText = nullptr;
    return ok;
}

bool Document::Parse(char* text, int options) {
    using namespace rapidxml;
    m_kParseResult.Clear();
    if (!text) {
        m_kParseResult.m_bError = true;
        return false;
    }
    m_pText = text;
    bool ok;
    if (options & 2) {
        ok = options & 1 ? m_pDocument->parse<default_flags | comment_nodes>(text)
                         : m_pDocument->parse<default_flags>(text);
    } else {
        ok = options & 1 ? m_pDocument->parse<default_flags | comment_nodes | no_data_nodes>(text)
                         : m_pDocument->parse<default_flags | no_data_nodes>(text);
    }
    m_pText = nullptr;
    return ok;
}

bool Document::GetRootElement(Element& root) const {
    for (auto n = m_pDocument->first; n; n = n->next) {
        if (n->type == rapidxml::node_element) {
            root.m_pNode = n;
            return true;
        }
    }
    return false;
}

} // namespace XML
