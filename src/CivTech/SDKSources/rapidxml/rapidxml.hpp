#pragma once

// Windows XP2 includes a modified RapidXML implementation. Names and values
// are slices of the caller's mutable buffer. The document owns nodes and any
// strings copied by the setters. Clearing rewinds the pool for reuse.
#include <cstdint>
#include <cstring>
#include <new>
#include <utility>

namespace rapidxml {

template<class Ch> class xml_document;

template<class Ch>
size_t measure(const Ch* s) {
    auto end = s;
    while (*end) ++end;
    return end - s;
}

template<class Ch>
class memory_pool {
    friend class xml_document<Ch>;
    static constexpr size_t block_size = 65536;
    char* block;
    char* cursor;
    char* end;
    char* first_extra = nullptr;
    char storage[block_size];
    void* (*allocate)(size_t, void*) = nullptr;
    void (*release)(void*, void*) = nullptr;
    void* context = nullptr;

    static char* align(char* p) {
        return p + ((-reinterpret_cast<uintptr_t>(p)) & 7);
    }

    static char*& link(char* p) {
        return *reinterpret_cast<char**>(align(p));
    }

    void* allocate_aligned(size_t bytes) {
        char* p = align(cursor);
        if (p > end || bytes > static_cast<size_t>(end - p)) {
            size_t size = block_size;
            if (bytes > size) size = bytes;
            // Allow for alignment on both sides of the link pointer.
            constexpr size_t overhead = sizeof(char*) + 2 * 7;
            if (size > SIZE_MAX - overhead) throw std::bad_alloc();
            size += overhead;
            char* next = block == storage ? first_extra : link(block);
            // The link stores no size. Only reuse a block for a request
            // that fits in the minimum allocation.
            if (!next || bytes > block_size) {
                auto following = next;
                if (allocate) next = static_cast<char*>(allocate(size, context));
                else next = new char[size];
                if (!next) throw std::bad_alloc();
                link(next) = following;
                if (block == storage) first_extra = next;
                else link(block) = next;
            }
            block = next;
            cursor = align(block) + sizeof(char*);
            end = block + size;
            p = align(cursor);
        }
        cursor = p + bytes;
        return p;
    }

public:
    memory_pool() { clear(); }
    ~memory_pool() { clear_and_release_memory(); }

    void set_context(void* user) { context = user; }

    void set_allocator(void* (*alloc)(size_t, void*), void (*free)(void*, void*)) {
        allocate = alloc;
        release = free;
    }

    void clear() {
        block = storage;
        cursor = align(storage);
        end = storage + block_size;
    }

    void clear_and_release_memory() {
        for (auto p = first_extra; p;) {
            auto next = link(p);
            if (release) release(p, context);
            else delete[] p;
            p = next;
        }
        first_extra = nullptr;
        clear();
    }

    Ch* allocate_string(const Ch* text, size_t size) {
        if (!size) size = measure(text) + 1;
        auto copy = static_cast<Ch*>(allocate_aligned(size * sizeof(Ch)));
        if (text) std::memcpy(copy, text, size * sizeof(Ch));
        return copy;
    }
};

template<class Ch> class xml_node;

template<class Ch>
class xml_base {
public:
    Ch* name = nullptr;
    Ch* value = nullptr;
    size_t name_size;
    size_t value_size;
    xml_node<Ch>* parent = nullptr;
    static Ch empty;

    void set_name(Ch* p, size_t size) { name = p; name_size = size; }
    void set_value(Ch* p, size_t size) { value = p; value_size = size; }
    Ch* get_name() const { return name ? name : &empty; }
    Ch* get_value() const { return value ? value : &empty; }
    size_t get_name_size() const { return name ? name_size : 0; }
    size_t get_value_size() const { return value ? value_size : 0; }
};

template<class Ch> Ch xml_base<Ch>::empty = 0;

template<class Ch>
class xml_attribute : public xml_base<Ch> {
public:
    xml_attribute* prev;
    xml_attribute* next;
    xml_document<Ch>* document() const {
        return this->parent ? this->parent->document() : nullptr;
    }
};

enum node_type { node_document, node_element, node_data, node_cdata, node_comment };

template<class Ch>
class xml_node : public xml_base<Ch> {
public:
    node_type type;
    xml_node* first = nullptr;
    xml_node* last;
    xml_attribute<Ch>* first_attribute = nullptr;
    xml_attribute<Ch>* last_attribute;
    xml_node* prev;
    xml_node* next;

    void append_node(xml_node* child) {
        if (first) {
            child->prev = last;
            last->next = child;
        } else {
            child->prev = nullptr;
            first = child;
        }
        last = child;
        child->parent = this;
        child->next = nullptr;
    }

    void append_attribute(xml_attribute<Ch>* attr) {
        if (first_attribute) {
            attr->prev = last_attribute;
            last_attribute->next = attr;
        } else {
            attr->prev = nullptr;
            first_attribute = attr;
        }
        last_attribute = attr;
        attr->parent = this;
        attr->next = nullptr;
    }

    explicit xml_node(node_type t) : type(t) {}

    xml_document<Ch>* document() {
        auto root = this;
        while (root->parent) root = root->parent;
        return root->type == node_document ? static_cast<xml_document<Ch>*>(root) : nullptr;
    }
};

// The parser indexes these tables by unsigned UTF-8 bytes. Generate them
// from the character classes instead of spelling out 256 entries per class.
enum class chars {
    space, node_name, attribute_name, text, plain_text, single, plain_single,
    double_quote, plain_double_quote, digit
};

constexpr bool is_space(unsigned c) {
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

constexpr bool is_name(unsigned c) {
    return c && !is_space(c) && c != '/' && c != '>' && c != '?';
}

constexpr unsigned char classify(chars kind, unsigned c) {
    return kind == chars::space ? is_space(c)
         : kind == chars::node_name ? is_name(c)
         : kind == chars::attribute_name ? is_name(c) && c != '!' && c != '<' && c != '='
         : kind == chars::text ? c && c != '<'
         : kind == chars::plain_text ? c && c != '<' && c != '&'
         : kind == chars::single ? c && c != '\''
         : kind == chars::plain_single ? c && c != '\'' && c != '&'
         : kind == chars::double_quote ? c && c != '"'
         : kind == chars::plain_double_quote ? c && c != '"' && c != '&'
         : c >= '0' && c <= '9' ? c - '0'
         : c >= 'a' && c <= 'f' ? c - 'a' + 10
         : c >= 'A' && c <= 'F' ? c - 'A' + 10 : 255;
}

struct char_table {
    unsigned char entries[256];

    template<size_t... I>
    constexpr char_table(chars kind, std::index_sequence<I...>) : entries{classify(kind, I)...} {}
};

template<chars Kind>
struct lookup {
    static constexpr char_table table{Kind, std::make_index_sequence<256>()};

    static unsigned char test(char c) { return table.entries[static_cast<unsigned char>(c)]; }
};

template<chars Kind> constexpr char_table lookup<Kind>::table;

template<class Predicate>
void skip(char*& text) {
    auto p = text;
    while (Predicate::test(*p)) ++p;
    text = p;
}

enum parse_flags {
    no_data_nodes = 1,
    no_terminators = 4,
    comment_nodes = 64,
    trim_whitespace = 1024,
    default_flags = trim_whitespace | no_terminators
};

template<class Ch>
class xml_document : public xml_node<Ch>, public memory_pool<Ch> {
    using node = xml_node<Ch>;
    using attribute = xml_attribute<Ch>;
    using whitespace = lookup<chars::space>;
    using node_name = lookup<chars::node_name>;
    using attribute_name = lookup<chars::attribute_name>;
    using digit = lookup<chars::digit>;
    struct text_pred : lookup<chars::text> {};
    struct text_pure_no_ws_pred : lookup<chars::plain_text> {};

    template<int Flags>
    bool insert_coded_character(Ch*& out, unsigned long code) {
        if (code < 0x80) {
            out[0] = static_cast<Ch>(code);
            ++out;
        } else if (code < 0x800) {
            out[1] = static_cast<Ch>((code & 63) | 0x80);
            code >>= 6;
            out[0] = static_cast<Ch>(code | 0xc0);
            out += 2;
        } else if (code < 0x10000) {
            out[2] = static_cast<Ch>((code & 63) | 0x80);
            code >>= 6;
            out[1] = static_cast<Ch>((code & 63) | 0x80);
            code >>= 6;
            out[0] = static_cast<Ch>(code | 0xe0);
            out += 3;
        } else if (code < 0x110000) {
            out[3] = static_cast<Ch>((code & 63) | 0x80);
            code >>= 6;
            out[2] = static_cast<Ch>((code & 63) | 0x80);
            code >>= 6;
            out[1] = static_cast<Ch>((code & 63) | 0x80);
            code >>= 6;
            out[0] = static_cast<Ch>(code | 0xf0);
            out += 4;
        } else return false;
        return true;
    }

    template<class Predicate, class Plain, int Flags>
    Ch* skip_and_expand_character_refs(Ch*& text) {
        skip<Plain>(text);
        Ch* in = text;
        Ch* out = text;
        while (Predicate::test(*in)) {
            if (*in == '&') {
                switch (in[1]) {
                case 'a':
                    if (in[2] == 'm' && in[3] == 'p' && in[4] == ';') {
                        *out++ = '&';
                        in += 5;
                        continue;
                    }
                    if (in[2] == 'p' && in[3] == 'o' && in[4] == 's' && in[5] == ';') {
                        *out++ = '\'';
                        in += 6;
                        continue;
                    }
                    break;
                case 'l':
                    if (in[2] == 't' && in[3] == ';') {
                        *out++ = '<';
                        in += 4;
                        continue;
                    }
                    break;
                case 'g':
                    if (in[2] == 't' && in[3] == ';') {
                        *out++ = '>';
                        in += 4;
                        continue;
                    }
                    break;
                case 'q':
                    if (in[2] == 'u' && in[3] == 'o' && in[4] == 't' && in[5] == ';') {
                        *out++ = '"';
                        in += 6;
                        continue;
                    }
                    break;
                case '#': {
                    unsigned long code;
                    if (in[2] == 'x') {
                        in += 3;
                        code = 0;
                        while (true) {
                            unsigned char value = digit::test(*in);
                            if (value == 255) break;
                            code = code * 16 + value;
                            ++in;
                        }
                    } else {
                        in += 2;
                        code = 0;
                        while (true) {
                            unsigned char value = digit::test(*in);
                            if (value == 255) break;
                            code = code * 10 + value;
                            ++in;
                        }
                    }
                    insert_coded_character<Flags>(out, code);
                    if (*in != ';') return nullptr;
                    ++in;
                    continue;
                }
                }
            }
            *out++ = *in++;
        }
        text = in;
        return out;
    }

    template<int Flags>
    node* parse_comment(Ch*& text) {
        Ch* start = text;
        while (!(text[0] == '-' && text[1] == '-' && text[2] == '>')) {
            if (!*text) return nullptr;
            ++text;
        }
        if (!(Flags & comment_nodes)) {
            text += 3;
            return nullptr;
        }
        auto n = this->allocate_node(node_comment);
        n->set_value(start, text - start);
        text += 3;
        return n;
    }

    template<int Flags>
    node* parse_cdata(Ch*& text) {
        Ch* start = text;
        while (!(text[0] == ']' && text[1] == ']' && text[2] == '>')) {
            if (!*text) return nullptr;
            ++text;
        }
        if (Flags & no_data_nodes) {
            text += 3;
            return nullptr;
        }
        auto n = this->allocate_node(node_cdata);
        n->set_value(start, text - start);
        text += 3;
        return n;
    }

    template<int Flags>
    node* parse_doctype(Ch*& text) {
        while (*text != '>') {
            switch (*text) {
            case 0: return nullptr;
            case '[': {
                ++text;
                int level = 1;
                while (level > 0) {
                    switch (*text) {
                    case 0: return nullptr;
                    case '[': ++level; break;
                    case ']': --level; break;
                    }
                    ++text;
                }
                break;
            }
            default: ++text;
            }
        }
        ++text;
        return nullptr;
    }

    template<int Flags>
    bool parse_node_attributes(Ch*& text, node* parent) {
        while (attribute_name::test(*text)) {
            auto start = text;
            ++text;
            skip<attribute_name>(text);
            if (text == start) return false;
            auto attr = this->allocate_attribute();
            attr->set_name(start, text - start);
            parent->append_attribute(attr);
            skip<whitespace>(text);
            if (*text != '=') return false;
            ++text;
            skip<whitespace>(text);
            Ch quote = *text;
            if (quote != '\'' && quote != '"') return false;
            ++text;
            start = text;
            auto end = quote == '\''
                ? skip_and_expand_character_refs<lookup<chars::single>,lookup<chars::plain_single>,Flags>(text)
                : skip_and_expand_character_refs<lookup<chars::double_quote>,lookup<chars::plain_double_quote>,Flags>(text);
            if (!end) return false;
            attr->value = start;
            attr->value_size = end - start;
            if (*text != quote) return false;
            ++text;
            skip<whitespace>(text);
        }
        return true;
    }

    template<int Flags>
    Ch parse_and_append_data(node* parent, Ch*& text, Ch* start) {
        if (Flags & trim_whitespace) start = text;
        auto end = skip_and_expand_character_refs<text_pred,text_pure_no_ws_pred,Flags>(text);
        // A malformed numeric reference can leave no decoded range.
        if (!end) return 0;
        if (Flags & trim_whitespace)
            while (end > start && whitespace::test(end[-1])) --end;
        if (!(Flags & no_data_nodes)) {
            auto data = this->allocate_node(node_data);
            data->value = start;
            data->value_size = end - start;
            parent->append_node(data);
        }
        if (!*parent->get_value()) {
            parent->value = start;
            parent->value_size = end - start;
        }
        return *text;
    }

    template<int Flags>
    bool parse_node_contents(Ch*& text, node* parent) {
        while (true) {
            auto start = text;
            skip<whitespace>(text);
            Ch c = *text;
            for (;;) {
                if (!c) return false;
                if (c == '<') break;
                c = parse_and_append_data<Flags>(parent, text, start);
            }
            if (text[1] == '/') {
                text += 2;
                skip<node_name>(text);
                skip<whitespace>(text);
                if (*text != '>') return false;
                ++text;
                return true;
            }
            ++text;
            if (auto child = parse_node<Flags>(text)) parent->append_node(child);
        }
    }

    template<int Flags>
    node* parse_element(Ch*& text) {
        auto element = this->allocate_node(node_element);
        auto start = text;
        skip<node_name>(text);
        if (text == start) return nullptr;
        element->set_name(start, text - start);
        skip<whitespace>(text);
        parse_node_attributes<Flags>(text, element);
        if (*text == '>') {
            ++text;
            parse_node_contents<Flags>(text, element);
        } else if (*text == '/') {
            ++text;
            if (*text != '>') return nullptr;
            ++text;
        } else return nullptr;
        return element;
    }

    node* skip_instruction(Ch*& text) {
        while (!(text[0] == '?' && text[1] == '>')) {
            if (!*text) return nullptr;
            ++text;
        }
        text += 2;
        return nullptr;
    }

    template<int Flags>
    node* parse_node(Ch*& text) {
        switch (*text) {
        case '?': {
            auto start = text + 1;
            text = start;
            if ((start[0] == 'x' || start[0] == 'X') && (start[1] == 'm' || start[1] == 'M')
                && (start[2] == 'l' || start[2] == 'L') && whitespace::test(start[3])) {
                text += 4;
                return skip_instruction(text);
            }
            return skip_instruction(text);
        }
        case '!':
            switch (text[1]) {
            case '-':
                if (text[2] == '-') {
                    text += 3;
                    return parse_comment<Flags>(text);
                }
                break;
            case '[':
                if (text[2] == 'C' && text[3] == 'D' && text[4] == 'A'
                    && text[5] == 'T' && text[6] == 'A' && text[7] == '[') {
                    text += 8;
                    return parse_cdata<Flags>(text);
                }
                break;
            case 'D':
                if (text[2] == 'O' && text[3] == 'C' && text[4] == 'T'
                    && text[5] == 'Y' && text[6] == 'P' && text[7] == 'E' && whitespace::test(text[8])) {
                    text += 9;
                    return parse_doctype<Flags>(text);
                }
                break;
            }
            ++text;
            while (*text != '>') {
                if (!*text) return nullptr;
                ++text;
            }
            ++text;
            return nullptr;
        default:
            return parse_element<Flags>(text);
        }
    }

public:
    template<int Flags>
    bool parse(Ch* text) {
        clear();
        if (text[0] == Ch(0xef) && text[1] == Ch(0xbb) && text[2] == Ch(0xbf)) text += 3;
        while (true) {
            skip<whitespace>(text);
            if (!*text) return true;
            if (*text != '<') return false;
            ++text;
            if (auto child = parse_node<Flags>(text)) this->append_node(child);
        }
    }

    node* allocate_node(node_type type) {
        return new (this->allocate_aligned(sizeof(node))) node(type);
    }

    attribute* allocate_attribute() {
        return new (this->allocate_aligned(sizeof(attribute))) attribute;
    }

    xml_document() : xml_node<Ch>(node_document) {}

    void clear() {
        for (auto n = this->first; n; n = n->next) n->parent = nullptr;
        this->first = nullptr;
        for (auto a = this->first_attribute; a; a = a->next) a->parent = nullptr;
        this->first_attribute = nullptr;
        memory_pool<Ch>::clear();
    }
};

static_assert(sizeof(xml_document<char>) == 0x10098, "Windows XML document layout");

inline bool equal(const char* p, size_t count, const char* q, size_t size) {
    if (count != size) return false;
    const auto end = p + count;
    while (p < end) {
        if (*p != *q) return false;
        ++p;
        ++q;
    }
    return true;
}

template<class T>
__forceinline T* find_named(T* const& first, const char* name, size_t size) {
    if (name) {
        if (!size) size = measure(name);
        for (auto n = first; n; n = n->next) {
            if (equal(n->get_name(), n->get_name_size(), name, size)) return n;
        }
        return nullptr;
    }
    return first;
}

} // namespace rapidxml
