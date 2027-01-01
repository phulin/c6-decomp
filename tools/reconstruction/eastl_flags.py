"""Install and select the open-source EASTL headers for XP2 declaration checks."""
import hashlib
from pathlib import Path
import subprocess
import tarfile

CACHE = Path(__file__).resolve().parents[2] / "target/reconstruction"
VERSION = "3.05.02"
INCLUDE = CACHE / f"EASTL-{VERSION}/include"
SHA256 = "ef837d508c84322db6a329d9bbd9c41481c6e38cf35ea058a8e5a17a82d59dd7"


def xp2_map_assignment(header):
    """Use map's copy assignment for rvalues, leaving multimap alone."""
    # DiplomacyBlackboard::operator=(DiplomacyBlackboard&&) at 0x2ac9de0
    # moves its Types::Vector but calls three const-reference map assignments
    # (0x2ac9e90, 0x2ac9ea0 and 0x2ac9eb0). All nine XP2 map assignments
    # take const references. The move overload in 3.05.02 wins instead.
    text = header.read_text()
    start = text.index("\n\tclass map\n")
    end = text.index("\n\tclass multimap\n", start)
    body = text[start:end]
    move = ("\t\t\tthis_type& operator=(this_type&& x) "
            "{ return (this_type&)base_type::operator=(eastl::move(x)); }\n")
    if body.count("this_type& operator=(const this_type& x)") != 1:
        raise ValueError("Unexpected EASTL map copy assignment")
    if "operator=(this_type&&" not in body:
        return
    if body.count(move) != 1:
        raise ValueError("Unexpected EASTL map move assignment")
    header.write_text(text[:start] + body.replace(move, "") + text[end:])


def xp2_map_index(header):
    """No XP2 map uses operator[](Key&&). Temporary keys such as plot indices
    (0x295f060) go through the const reference overload."""
    original = text = header.read_text()
    for body in ("\t\t\tT& operator[](Key&& key); \n",
                 "\t\ttemplate <typename Key, typename T, typename Compare, typename Allocator>\n"
                 "\t\tinline T& map<Key, T, Compare, Allocator>::operator[](Key&& key)\n"):
        if text.count(body) != 1:
            raise ValueError("Unexpected EASTL map index operator")
        guard = "#if EASTL_MOVE_SEMANTICS_ENABLED\n" + body
        text = text.replace(guard, "#if 0\n" + body)
        if "#if 0\n" + body not in text:
            raise ValueError("Unexpected EASTL map index guard")
    if text != original:
        header.write_text(text)


def xp2_vector_capacity(header):
    """Allow set_capacity to shrink vectors of non-default-constructible elements."""
    # XP2 0x2cfc550 destroys the discarded range directly. Calling resize
    # here would also instantiate its grow path for Map::MergeRegion.
    text = header.read_text()
    condition = "\t\t\telse if(n < (size_type)(mpEnd - mpBegin))\n"
    before = condition + "\t\t\t\tresize(n);\n"
    after = (condition + "\t\t\t{\n"
             "\t\t\t\teastl::destruct(mpBegin + n, mpEnd);\n"
             "\t\t\t\tmpEnd = mpBegin + n;\n"
             "\t\t\t}\n")
    if text.count(after) == 1 and before not in text:
        return
    if text.count(before) != 1:
        raise ValueError("Unexpected EASTL vector::set_capacity shrink path")
    header.write_text(text.replace(before, after))


def xp2_vector_growth(header):
    """Recover XP2's insert and erase paths for vector resize and full push_back."""
    # All 31 vector<T>::resize(unsigned) instances in XP2 take these two
    # paths. In particular 0x2a48e70 and 0x2829330 construct a single
    # temporary, then insert copies of it into the expanded tail.
    text = header.read_text()
    start = text.index("inline void vector<T, Allocator>::resize(size_type n)\n")
    end = text.index("\n\t}", start)
    definition = text[start:end]
    body = ("inline void vector<T, Allocator>::resize(size_type n)\n"
            "\t{\n"
            "\t\tif(n > (size_type)(mpEnd - mpBegin))\n"
            "\t\t\tinsert(mpEnd, n - (size_type)(mpEnd - mpBegin), value_type());\n"
            "\t\telse\n"
            "\t\t\terase(mpBegin + n, mpEnd);")
    if definition != body and "DoInsertValuesEnd(n - ((size_type)(mpEnd - mpBegin)));" not in definition:
        raise ValueError("Unexpected EASTL vector::resize implementation")
    updated = text[:start] + body + text[end:]
    old = "insert(const_iterator position, size_type n, const value_type& value)"
    new = old.replace("const_iterator", "iterator")
    if updated.count(old) == 2 and new not in updated:
        updated = updated.replace(old, new)
    elif updated.count(new) != 2 or old in updated:
        raise ValueError("Unexpected EASTL vector::insert signature")
    # 0x2cfc4c0 branches to DoInsertValue at the previous end, which
    # also instantiates the move operations for the existing elements.
    old = "\t\t\tDoInsertValueEnd(value);"
    new = "\t\t\tDoInsertValue(mpEnd, value);"
    if updated.count(old) == 1 and new not in updated:
        updated = updated.replace(old, new)
    elif updated.count(new) != 1 or old in updated:
        raise ValueError("Unexpected EASTL vector::push_back implementation")
    if updated != text:
        header.write_text(updated)


def xp2_vector_insertion(header):
    """Keep the XP2 typed insert overloads alongside EASTL's variadic emplace path."""
    text = header.read_text()
    # The full-vector branch goes through DoInsertValue for const references,
    # rvalues (0x27304b0), and default insertion (0x20453f0).
    start = text.index("inline void vector<T, Allocator>::push_back(value_type&& value)")
    end = text.index("return *(mpEnd - 1)", start)
    growth = text[start:end]
    for argument in ("eastl::move(value)", "value_type()"):
        before = f"DoInsertValueEnd({argument});"
        after = f"DoInsertValue(mpEnd, {argument});"
        if growth.count(before) == 1 and after not in growth:
            growth = growth.replace(before, after)
        elif growth.count(after) != 1 or before in growth:
            raise ValueError("Unexpected EASTL vector::push_back growth")
    updated = text[:start] + growth + text[end:]
    # ParkData 0x2a0ab10 and 0x2a0a4b0 take mutable iterators. When capacity
    # remains both move the last element, shift the tail, then assign through
    # the adjusted source pointer. Only the latter moves the argument.
    if "DoInsertValue(iterator position, const value_type& value)" not in updated:
        decl = updated.index("void DoInsertValue(const_iterator position, Args&&... args);")
        start = updated.index("\n\t\t#else", decl)
        end = updated.index("\n\t\t#endif", start)
        typed_decls = updated[start + len("\n\t\t#else"):end]
        updated = (updated[:start] + "\n\t\t#endif" + typed_decls
                   + updated[end + len("\n\t\t#endif"):])
        impl = updated.index("void vector<T, Allocator>::DoInsertValue(const_iterator position, Args&&... args)")
        start = updated.index("\n\t#else", impl)
        end = updated.index("\n\t#endif", start)
        typed = updated[start + len("\n\t#else"):end]
        typed = typed.replace("const T* pValue = &value;", "T* pValue = &value;", 1)
        move = typed.index("eastl::destruct(destPosition);")
        stop = typed.index("++mpEnd;", move)
        typed = typed[:move] + "*destPosition = eastl::move(*pValue);\n\t\t\t\t\t" + typed[stop:]
        typed = typed.replace("value_type(*(mpEnd - 1));", "value_type(eastl::move(*(mpEnd - 1)));")
        updated = updated[:start] + "\n\t#endif" + typed + updated[end + len("\n\t#endif"):]
        for arg in ("const value_type& value", "value_type&& value"):
            signature = f"DoInsertValue(const_iterator position, {arg})"
            if updated.count(signature) != 2:
                raise ValueError("Unexpected EASTL typed vector insertion overloads")
            updated = updated.replace(signature, signature.replace("const_iterator", "iterator"))
    # MergeRegion inserts ranges of vertex IDs, edges and triangles.
    # The public overload (0x2cfb4d0) and both dispatch helpers
    # (0x2cfd270, 0x2cfd280) take mutable destination iterators.
    for signature in (
        "insert(const_iterator position, InputIterator first, InputIterator last)",
        "DoInsert(const_iterator position, InputIterator first, InputIterator last, false_type)",
        "DoInsertFromIterator(const_iterator position, BidirectionalIterator first,",
    ):
        mutable = signature.replace("const_iterator", "iterator")
        if updated.count(signature) == 2 and mutable not in updated:
            updated = updated.replace(signature, mutable)
        elif updated.count(mutable) != 2 or signature in updated:
            raise ValueError(f"Unexpected EASTL vector range insertion: {signature}")
    # The initializer-list overload forwards to the same dispatch helper.
    before = "DoInsert(position, ilist.begin(), ilist.end(), false_type());"
    after = "DoInsert(mpBegin + n, ilist.begin(), ilist.end(), false_type());"
    if updated.count(before) == 1 and after not in updated:
        updated = updated.replace(before, after)
    elif updated.count(after) != 1 or before in updated:
        raise ValueError("Unexpected EASTL vector initializer list insertion")
    if updated != text:
        header.write_text(updated)


def xp2_mutable_erase(header):
    """XP2 exports mutable iterator overloads of vector, vector_map and rbtree erase."""
    text = header.read_text()
    # e.g. CivicTypes at 0x21dff10 and 0x27cba80, reversed TechTypes at
    # 0x2829a70. The reverse overloads delegate to the forward overloads.
    # The three rbtree::erase instances at 0x269b290, 0x2a37e10 and
    # 0x2d13410 likewise take a mutable iterator. Ranges use that overload.
    original_text = text
    for iterator in ("iterator", "reverse_iterator"):
        for args in ("{} position", "{} first, {} last"):
            signature = "erase(" + args.format(iterator, iterator) + ")"
            original = signature.replace(iterator, "const_" + iterator)
            if text.count(signature) == 2 and original not in text:
                continue
            if text.count(original) != 2 or signature in text:
                raise ValueError(f"Unexpected EASTL {header.name} signature: {original}")
            text = text.replace(original, signature)
    if text != original_text:
        header.write_text(text)


def xp2_iterator_access(include):
    """Restore XP2 exception coverage for container size and iterator access."""
    # The diplomacy reader (0x2a9c9b0) has separate cleanup entries
    # for mutable rbtree and vector_map begin/end calls. vector_map
    # inherits these accessors from vector. The river query (0x2de7750)
    # likewise has cleanup for const reverse iteration.
    signatures = {
        # CalculatePoints (0x23929e0) has cleanup for the const hash
        # iterators. Their definitions are inside the class.
        "internal/hashtable.h": (None, (
            ("const_iterator", "begin() const"), ("const_iterator", "end() const"))),
        "internal/red_black_tree.h": ("rbtree<K, V, C, A, E, bM, bU>", (
            ("iterator", "begin()"), ("iterator", "end()"),
            # DiplomacyBlackboard::toString (0x2ada980) gives begin and end
            # their own cleanup entries in each const map loop.
            ("const_iterator", "begin() const"), ("const_iterator", "end() const"))),
        # IsFloodable (0x2de9d00) saves the stack before its early return.
        # Clang 6 would shrink-wrap the call if size() were noexcept.
        "vector.h": ("vector<T, Allocator>", (
            ("size_type", "size() const"),
            ("iterator", "begin()"), ("iterator", "end()"),
            ("const_reverse_iterator", "rbegin() const"),
            ("const_reverse_iterator", "rend() const"))),
    }
    for name, (owner, methods) in signatures.items():
        header = include / "EASTL" / name
        original = header.read_text()
        lines = original.splitlines(keepends=True)
        for result, method in methods:
            declaration = f"{result} {method}"
            forms = (declaration + ";", f"{owner}::{method}") if owner else (declaration,)
            for signature in forms:
                indices = [i for i, line in enumerate(lines)
                           if " ".join(line.replace(" EA_NOEXCEPT", "").split()) == signature]
                if len(indices) != 1:
                    raise ValueError(f"Unexpected EASTL {name} signature: {signature}")
                i = indices[0]
                lines[i] = lines[i].replace(" EA_NOEXCEPT", "")
        updated = "".join(lines)
        if updated != original:
            header.write_text(updated)


def xp2_pair(header):
    """Preserve trivial pair copy assignment and move construction."""
    # XP2 vector_map::insert at 0x2ab5070 returns pair<iterator, bool>
    # in registers. A user-defined move ctor adds a hidden result pointer
    # at the call sites (e.g. 0x2a9e620) even when both elements are trivial.
    original = header.read_text()
    guard = "#if (EABASE_VERSION_N >= 20040) && !defined(EA_COMPILER_NO_DEFAULTED_FUNCTIONS)"
    move = "\n\t\t\t\tpair(pair&& p) = default;"
    restricted = guard + " && defined(_MSC_VER) && (EA_COMPILER_VERSION >= 1900)" + move
    updated = original
    if guard + move not in updated:
        if updated.count(restricted) != 1:
            raise ValueError("Unexpected EASTL pair move constructor")
        updated = updated.replace(restricted, guard + move)

    # The power-resource heap at 0x2b71c10 copies pair<ResourceTypes,
    # int> in one 64-bit load/store. Preserve memberwise assignment
    # for nontrivial elements and let Clang derive the exception spec.
    copy = ("pair& operator=(const pair& p) EA_NOEXCEPT_IF(eastl::is_nothrow_copy_assignable<T1>::value"
            " && eastl::is_nothrow_copy_assignable<T2>::value)\n"
            "\t\t{\n\t\t\tfirst  = p.first;\n\t\t\tsecond = p.second;\n"
            "\t\t\treturn *this;\n\t\t}")
    default = "pair& operator=(const pair&) = default;"
    if default not in updated:
        if updated.count(copy) != 1:
            raise ValueError("Unexpected EASTL pair copy assignment")
        updated = updated.replace(copy, default)
    if updated != original:
        header.write_text(updated)


def xp2_make_pair(header):
    """Use the by-value make_pair from EASTL, preserving moves elsewhere."""
    # At 0x2a5be30 and 0x2b74be0 both arguments arrive in registers and
    # the pair constructor takes const references. The vector overload at
    # 0x297ae30 also passes both parameters by value and copies them.
    text = header.read_text()
    forwarding = "make_pair(T1&& a, T2&& b)"
    by_value = "inline pair<T1, T2> make_pair(T1 a, T2 b)"
    if text.count(by_value) == 2 and forwarding not in text:
        return
    if text.count(forwarding) != 1 or text.count(by_value) != 1:
        raise ValueError("Unexpected EASTL make_pair overloads")
    start = text.rindex("EA_CPP14_CONSTEXPR", 0, text.index(forwarding))
    end = text.index("\n\t\t}", text.index(forwarding)) + 4
    copy = text.index(by_value)
    copy_end = text.index("\n\t\t}", copy) + 4
    header.write_text(text[:start] + text[copy:copy_end] + text[end:])


def xp2_converting_pair(header):
    """Restore XP2's one-argument converting pair constructor."""
    # At 0x2bab6f0 and 0x2bab920, for_each converts a const-key pair to
    # the serializer's value type without passing an enable_if pointer.
    text = header.read_text()
    signature = "pair(const pair<U, V>& p"
    constraint = (", typename eastl::enable_if<eastl::is_convertible<const U&, T1>::value && "
                  "eastl::is_convertible<const V&, T2>::value>::type* = 0")
    if text.count(signature + ")") == 1:
        return
    if text.count(signature + constraint + ")") != 1:
        raise ValueError("Unexpected EASTL converting pair constructor")
    header.write_text(text.replace(signature + constraint + ")", signature + ")"))


def xp2_min(header):
    """XP2 passes both operands by reference, including scalar types."""
    # int at 0x2bea450, unsigned at 0x2c4f940. The newer SFINAE overload
    # for scalars passes values, changing both the symbol and the caller.
    original = header.read_text()
    signature = "inline EA_CONSTEXPR const T&\n\t\tmin(const T& a, const T& b)"
    if signature in original:
        return
    start = original.index("inline EA_CONSTEXPR typename eastl::enable_if<"
                           "eastl::is_scalar<T>::value, T>::type\n\t\tmin(T a, T b)")
    end = original.index("min(const T& a, const T& b)", start)
    if original[start:end].count("return b < a ? b : a;") != 1:
        raise ValueError("Unexpected EASTL min overloads")
    header.write_text(original[:start] + "inline EA_CONSTEXPR const T&\n\t\t" + original[end:])


def xp2_iterator_swap(header):
    """Restore XP2's direct swap for equal iterator value and reference types."""
    # At 0x2d0fb80 the partition's cleanup covers iter_swap even for
    # a nothrow-movable StartRegion. The newer conditional noexcept would
    # eliminate this path, so keep the original swap declaration consistent.
    for path, gap in ((header, " "), (header.parent / "internal/functional_base.h", "\n\t")):
        signature = "inline void swap(T& a, T& b)"
        qualified = (signature + " EA_NOEXCEPT_IF(eastl::is_nothrow_move_constructible<T>::value &&"
                     + gap + "eastl::is_nothrow_move_assignable<T>::value)")
        declaration = path.read_text()
        if declaration.count(qualified) == 1:
            path.write_text(declaration.replace(qualified, signature))
        elif declaration.count(signature) != 1 or signature + " EA_NOEXCEPT" in declaration:
            raise ValueError(f"Unexpected EASTL swap declaration in {path}")
    text = header.read_text()
    # The AreaSplits iter_swap (0x2d06090) jumps directly to swap
    # (0x2d060a0). Its three transfers use no out-of-line move helpers.
    # Keep the heterogeneous path and unqualified ADL lookup.
    condition = ("eastl::type_and<eastl::is_same<value_type_a, value_type_b>::value, "
                 "eastl::is_same<value_type_a&, reference_a>::value, "
                 "eastl::is_same<value_type_b&, reference_b>::value >::value")
    old = f"eastl::iter_swap_impl<{condition} >::iter_swap(a, b);"
    new = (f"if constexpr ({condition})\n"
           "\t\t\tswap(*a, *b);\n"
           "\t\telse\n"
           "\t\t\teastl::iter_swap_impl<false>::iter_swap(a, b);")
    if text.count(old) == 1 and new not in text:
        updated = text.replace(old, new)
    elif text.count(new) == 1 and old not in text:
        updated = text
    else:
        raise ValueError("Unexpected EASTL iter_swap dispatch")
    start = updated.index("inline void swap(T& a, T& b)")
    end = updated.index("\n\t}", start)
    body = updated[start:end]
    if body.count("EASTL_MOVE(") == 3:
        body = body.replace("EASTL_MOVE(", "static_cast<T&&>(")
        body = body.replace("  // EASTL_MOVE uses EASTL::move when available, else is a no-op.", "")
    elif body.count("static_cast<T&&>(") != 3 or "EASTL_MOVE(" in body:
        raise ValueError("Unexpected EASTL swap implementation")
    updated = updated[:start] + body + updated[end:]
    if updated != text:
        header.write_text(updated)


def xp2_sort(header):
    """Restore XP2 merge sort and the namespace of quick_sort_impl."""
    from eastl_vector import _replace

    # The scratch buffer is freed with its allocation alignment at 0x21a2d88.
    # At 0x21a2e9e the third quarter uses signed division. XP2's 32-bit
    # container sizes fit the sum in a 64-bit iterator difference.
    _replace(header, [
        ("EASTLFree(allocator, pBuffer, nCount * sizeof(value_type));",
         "deallocate_memory(allocator, pBuffer, nCount * sizeof(value_type), EASTL_ALIGN_OF(value_type), 0);"),
        ("const difference_type nQ3((difference_type)(((size_t)nMid + (size_t)nCount) >> 1));  "
         "// Equivalent to (nQ3 = (nMid + nCount) / 2) but handles the case of integer rollover.",
         "const difference_type nQ3((nMid + nCount) / 2);"),
    ])

    # The recursive helpers at 0x2d0f8c0 and 0x2d11450 belong to eastl.
    # Other helpers such as Log2 still belong to eastl::Internal.
    original = header.read_text()
    old = "eastl::Internal::quick_sort_impl<"
    new = "eastl::quick_sort_impl<"
    if original.count(new) == 4 and old not in original:
        return
    first = original.index("inline void quick_sort_impl(")
    start = original.rindex("\tnamespace Internal\n\t{\n", 0, first)
    body = original.index("\n", original.index("{", start)) + 1
    end = original.index("\n\t}\n", first)
    overloads = original[body:end]
    if (overloads.count("inline void quick_sort_impl(") != 2
            or overloads.count(old) != 2 or original.count(old) != 4):
        raise ValueError("Unexpected EASTL quick_sort_impl declarations")
    overloads = "\n".join(line.removeprefix("\t") for line in overloads.split("\n"))
    text = original[:start] + overloads + original[end + 3:]
    header.write_text(text.replace(old, new))


def xp2_list(header):
    """XP2 list erase (0x2917cb0, 0x28e40e0) and splice (0x29b5750)."""
    original = header.read_text()
    # The unequal-allocator splice paths call erase on the source list.
    lines = original.splitlines(keepends=True)
    declarations = [i for i, line in enumerate(lines) if "splice(" in line and "iterator position," in line]
    if len(declarations) != 12:
        raise ValueError("Unexpected EASTL list splice signatures")
    for i in declarations:
        lines[i] = lines[i].replace("const_iterator", "iterator")
    # SetPlayback (0x2d24ab3) passes three mutable list iterators.
    signature = "insert(const_iterator position, InputIterator first, InputIterator last)"
    mutable = signature.replace("const_iterator", "iterator")
    ranges = [i for i, line in enumerate(lines) if signature in line or mutable in line]
    if len(ranges) != 2:
        raise ValueError("Unexpected EASTL list range insert signatures")
    for i in ranges:
        lines[i] = lines[i].replace(signature, mutable)
    # The value overload (0x2757120) takes one as well.
    signature = "insert(const_iterator position, const value_type& value)"
    for i, line in enumerate(lines):
        lines[i] = line.replace(signature, signature.replace("const_iterator", "iterator"))
    # 0x2916d70 covers the mutable accessors. In both const emergency
    # queries (0x292ecf0 and 0x292edf0), begin and end have distinct
    # cleanup entries. Their iterator constructor must also permit
    # unwinding or Clang 6 infers that both accessors cannot throw.
    for signatures in (
        # Gossip deserialization (0x29b11c0) covers clear, and its
        # turn handler (0x29b1f60) covers size in a cleanup range.
        ("void clear()", "void list<T, Allocator>::clear()"),
        ("size_type size() const", "list<T, Allocator>::size() const"),
        ("iterator begin()", "list<T, Allocator>::begin()"),
        ("iterator end()", "list<T, Allocator>::end()"),
        ("const_iterator begin() const", "list<T, Allocator>::begin() const"),
        ("const_iterator end() const", "list<T, Allocator>::end() const"),
        # GetVisibilityForTurn (0x2756520) cleans up its result around both.
        ("const_reverse_iterator rbegin() const", "list<T, Allocator>::rbegin() const"),
        ("const_reverse_iterator rend() const", "list<T, Allocator>::rend() const"),
        # Its loop also cleans up around the reverse iterator, which steps
        # back and dereferences through these operators.
        ("this_type& operator--()", "ListIterator<T, Pointer, Reference>::operator--()"),
        ("reference operator*() const", "ListIterator<T, Pointer, Reference>::operator*() const"),
        ("ListIterator(const ListNodeBase* pNode)",
         "ListIterator<T, Pointer, Reference>::ListIterator(const ListNodeBase* pNode)"),
    ):
        for signature in signatures:
            matches = []
            for i, line in enumerate(lines):
                decl = " ".join(line.strip().removeprefix("inline ").split())
                if decl.removesuffix(";").removesuffix(" EA_NOEXCEPT") == signature:
                    matches.append(i)
            if len(matches) != 1:
                raise ValueError(f"Unexpected EASTL list signature: {signature}")
            i = matches[0]
            lines[i] = lines[i].replace(" EA_NOEXCEPT", "")
    text = "".join(lines)
    for old in ("erase(const_iterator position)", "erase(const_iterator first, const_iterator last)",
                "erase(const_reverse_iterator position)",
                "erase(const_reverse_iterator first, reverse_iterator last)",
                "const_iterator itLastBase(", "const_iterator itFirstBase(",
                "erase(const_iterator((ListNodeBase*)pNode)"):
        new = old.replace("const_", "")
        if old not in text and new not in text:
            raise ValueError(f"Unexpected EASTL list signature: {old}")
        text = text.replace(old, new)
    # 0x29b2260 splits off two halves, sorts both recursively and
    # merges by relinking nodes. Keep the in-place sort for fixed lists,
    # whose embedded storage cannot safely be copied onto each frame.
    signature = "void list<T, Allocator>::sort(Compare compare)\n\t{\n"
    old = signature + "\t\tDoSort(begin(), end(), size(), compare);\n"
    new = signature + r"""		if constexpr (!eastl::is_same<Allocator, eastl::allocator>::value)
			DoSort(begin(), end(), size(), compare);
		else if((mNode.mpNext != &mNode) && (mNode.mpPrev != mNode.mpNext))
		{
			this_type left(get_allocator());
			this_type right(get_allocator());
			iterator first(begin());
			iterator last(end());

			while((first != last) && (++first != last))
				--last;

			left.splice(left.begin(), *this, begin(), first);
			right.splice(right.begin(), *this);
			left.sort(compare);
			right.sort(compare);
			splice(begin(), left);
			merge(right, compare);
		}
"""
    if text.count(old) + text.count(new) != 1:
        raise ValueError("Unexpected EASTL list comparator sort")
    text = text.replace(old, new)
    # Every node is freed through the aligned helper (e.g. 0x2d66a40 + 0x3e),
    # with the alignment of its value: 4 for EntryStatus, 8 for pointers.
    for node in ("pTemp", "p"):
        old = f"EASTLFree(mAllocator, {node}, sizeof(node_type));"
        new = f"deallocate_memory(mAllocator, {node}, sizeof(node_type), EASTL_ALIGN_OF(T), 0);"
        if text.count(old) + text.count(new) != 1:
            raise ValueError("Unexpected EASTL list deallocation")
        text = text.replace(old, new)
    # Whole-list and range splices always relink. The local copies at 0x2d66c90
    # and 0x2d66ce0 lost their unused arguments, so neither compares allocators,
    # and ReadPlots (0x2d64bb0) emits no insert or erase as a fallback.
    for tail in ("insert(position, x.begin(), x.end());\n\t\t\tx.clear();",
                 "insert(position, first, last);\n\t\t\tx.erase(first, last);"):
        end = "\t\telse\n\t\t{\n\t\t\t" + tail + "\n\t\t}\n"
        if end not in text:
            continue
        head, rest = text.split(end)
        head, body = head.rsplit("\t\tif(mAllocator == x.mAllocator)\n", 1)
        text = head + body + rest
    # Every XP2 list copies its values in: push_back (0x1f5e0b0) and insert
    # (0x2757120) take const references, and so does DoCreateNode.
    lines = text.splitlines(keepends=True)
    values = ("push_front", "push_back", "emplace", "::insert(", "iterator insert(",
              "DoCreateNode", "DoInsertValue")
    for i, line in enumerate(lines):
        if line.strip().startswith("#if EASTL_MOVE_SEMANTICS_ENABLED"):
            block = []
            for body in lines[i + 1:]:
                if body.strip().startswith(("#else", "#endif")):
                    break
                block.append(body)
            if any(name in body for body in block for name in values):
                lines[i] = line[:line.index("#")] + "#if 0\n"
    text = "".join(lines)
    if text != original:
        header.write_text(text)


def _string_view_layout(header):
    """XP2 stores [begin, end) and compares lengths after common prefixes."""
    text = header.read_text()
    if "const_pointer mpEnd = nullptr;" in text:
        return
    # The two pointer loads at 0x241b1a0 feed the range comparator at
    # 0x243dbc0. The pinned release has a count and only compares the prefix.
    replacements = [
        ("size_type mnCount = 0;", "const_pointer mpEnd = nullptr;"),
        ("mnCount(0)", "mpEnd(nullptr)"),
        ("mnCount(count)", "mpEnd(s + count)"),
        ("mnCount(CharStrlen(s))", "mpEnd(s + CharStrlen(s))"),
        ("mpBegin + mnCount", "mpEnd"),
        ("return mnCount;", "return static_cast<size_type>(mpEnd - mpBegin);"),
        ("mnCount == 0", "mpBegin == mpEnd"),
        ("swap(mnCount, v.mnCount)", "swap(mpEnd, v.mpEnd)"),
        ("mpBegin += n;\n\t\t\tmnCount -= n;", "mpBegin += n;"),
        ("mnCount -= n;", "mpEnd -= n;"),
        ("find_first_of(sw.mpBegin, pos, mnCount)", "find_first_of(sw.mpBegin, pos, sw.size())"),
        ("mnCount", "size()"),
        ("return Compare(mpBegin, sw.data(), eastl::min_alt(size(), sw.size()));",
         "return compare(mpBegin, mpEnd, sw.mpBegin, sw.mpEnd);"),
        ("return compare(basic_string_view(s));",
         "return compare(mpBegin, mpEnd, s, s + CharStrlen(s));"),
        ("protected:\n\t\tconst_pointer mpBegin", """protected:
        static EA_CPP14_CONSTEXPR int compare(const T* first1, const T* last1,
                                              const T* first2, const T* last2)
        {
            const auto n1 = last1 - first1;
            const auto n2 = last2 - first2;
            const int order = Compare(first1, first2, eastl::min_alt(n1, n2));
            if (order) return order;
            return n1 < n2 ? -1 : n1 > n2;
        }

        const_pointer mpBegin"""),
    ]
    for old, new in replacements:
        if old not in text:
            raise ValueError(f"Unexpected EASTL string_view, missing {old!r}")
        text = text.replace(old, new)
    header.write_text(text)


def xp2_string_view(header):
    '''Restore XP2's two-stage C-string initialization and length scan.'''
    _string_view_layout(header)
    # 0x20dd2d0 clears both pointers and delegates to 0x20e2bb0.
    # Inlining strlen here changes exception cleanup in 0x23b2850.
    original = header.read_text()
    old = 'basic_string_view(const T* s) : mpBegin(s), mpEnd(s + CharStrlen(s)) {}'
    new = 'basic_string_view(const T* s) { RangeInitialize(s); }'
    member = "        const_pointer mpBegin = nullptr;"
    if old in original and member in original:
        text = original.replace(old, new).replace(member, '''        EA_CPP14_CONSTEXPR void RangeInitialize(const T* s)
        {
            mpBegin = s;
            mpEnd = s + CharStrlen(s);
        }

        const_pointer mpBegin = nullptr;''')
        header.write_text(text)
    elif new not in original or "void RangeInitialize(const T* s)" not in original:
        raise ValueError("Unexpected EASTL string_view initializer")

    # 0x1fcec40 walks the input to the first zero byte.
    traits = header.parent / "internal/char_traits.h"
    original = traits.read_text()
    start = original.index("inline size_t CharStrlen(const char8_t* p)")
    end = original.index("inline size_t CharStrlen(const char16_t* p)", start)
    text = original[:start] + '''inline size_t CharStrlen(const char8_t* p)
    {
        const char8_t* current = p;
        while (*current) ++current;
        return static_cast<size_t>(current - p);
    }

    ''' + original[end:]
    if text != original:
        traits.write_text(text)


def eastl_flags(build, include=INCLUDE):
    include = include.absolute()
    if not (include / "EASTL/internal/config.h").is_file():
        raise SystemExit("Run python3 -B tools/reconstruction/eastl_flags.py first")
    flags = ["-isystem", str(include)]
    flags.extend((build / "eastl-probe-flags.txt").read_text().splitlines())
    # XP2 DWARF: allocator DIE 0x74856 is empty, eastl_size_t is uint32_t
    # (config.h:1081), and ListBase 0x4b3e728 has only mNode and mAllocator.
    return flags + ["-DEASTL_NAME_ENABLED=0", "-DEASTL_SIZE_T_32BIT=1", "-DEASTL_LIST_SIZE_CACHE=0"]


if __name__ == "__main__":
    from eastl_vector import xp2_vector_helpers

    CACHE.mkdir(parents=True, exist_ok=True)
    archive = CACHE / f"EASTL-{VERSION}.tar.gz"
    if not archive.exists():
        url = f"https://codeload.github.com/electronicarts/EASTL/tar.gz/refs/tags/{VERSION}"
        partial = archive.with_suffix(".part")
        subprocess.run(["curl", "-fsSL", "--retry", "3", url, "-o", partial], check=True)
        partial.replace(archive)
    if hashlib.sha256(archive.read_bytes()).hexdigest() != SHA256:
        raise SystemExit(f"Wrong SHA-256 for {archive}")
    with tarfile.open(archive) as source:
        source.extractall(CACHE, filter="data")
    for header in ("vector.h", "vector_map.h", "internal/red_black_tree.h"):
        xp2_mutable_erase(INCLUDE / "EASTL" / header)
    xp2_map_assignment(INCLUDE / "EASTL/map.h")
    xp2_vector_capacity(INCLUDE / "EASTL/vector.h")
    xp2_vector_growth(INCLUDE / "EASTL/vector.h")
    xp2_vector_insertion(INCLUDE / "EASTL/vector.h")
    xp2_vector_helpers(INCLUDE)
    xp2_iterator_access(INCLUDE)
    xp2_pair(INCLUDE / "EASTL/utility.h")
    xp2_make_pair(INCLUDE / "EASTL/utility.h")
    xp2_converting_pair(INCLUDE / "EASTL/utility.h")
    xp2_iterator_swap(INCLUDE / "EASTL/utility.h")
    xp2_min(INCLUDE / "EASTL/algorithm.h")
    xp2_sort(INCLUDE / "EASTL/sort.h")
    xp2_list(INCLUDE / "EASTL/list.h")
    xp2_map_index(INCLUDE / "EASTL/map.h")
    xp2_string_view(INCLUDE / "EASTL/string_view.h")
    print(INCLUDE)
