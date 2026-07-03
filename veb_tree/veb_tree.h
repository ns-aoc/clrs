#include <bitset>
#include <cassert>
#include <iostream>
#include <optional>
#include <variant>
#include <memory>
#include <unordered_map>

#define BASE_N 4
#define POW_BASE_N_2 (1 << BASE_N)

template <unsigned int N>
class VEBTree {
    using BitSet = std::bitset<POW_BASE_N_2>;

    class Recurs {
        // A VEB tree with universe of size |U|=2^N has a summary of size sqrt(|U|)=2^(N/2)
        // and a maximum of 2^(N/2) children each of size 2^(N/2)
        std::unordered_map<unsigned int, VEBTree<N/2>> children; // [0] is summary

    public:
        Recurs() {
            children[0] = VEBTree<N/2>();
        }
        std::optional<unsigned int> min;
        std::optional<unsigned int> max;

        // summary.contains(high) <--> rs.hasChild(high)
        const VEBTree<N/2>& getSummary() const { return children.at(0); }
        VEBTree<N/2>& getSummary()             { return children[0]; }
        const bool hasChild(const unsigned int i)          const { return children.contains(i + 1); }
        const VEBTree<N/2>& getChild(const unsigned int i) const { return children.at(i + 1); }
        VEBTree<N/2>& getChild(const unsigned int i)             { return children[i + 1]; }

        size_t size() const {
            return sizeof(*this) + sizeof(*children) + (children[0].size() * children.size());
        }
    };

    std::variant<BitSet, Recurs> v;
public:
    static constexpr std::pair<unsigned int, unsigned int> splitNumber(const unsigned int i);
    static constexpr unsigned int rebuildNumber(const unsigned int high, const unsigned int low);

public:
    VEBTree();
    size_t size() const;
    std::optional<unsigned int> min() const;
    std::optional<unsigned int> max() const;
    void insert(const unsigned int i);
    bool contains(const unsigned int i) const;
    void erase(const unsigned int i);
    std::optional<unsigned int> findSuccessor(const unsigned int i) const;
    std::optional<unsigned int> findPredecessor(const unsigned int i) const;
};

template <>
VEBTree<BASE_N>::VEBTree() : v(std::in_place_type<BitSet>) {
}

template <unsigned int N>
VEBTree<N>::VEBTree() : v(std::in_place_type<Recurs>) {
    static_assert(N == 8 || N == 16 || N == 32 || N == 64);
}

template <unsigned int N>
constexpr std::pair<unsigned int, unsigned int> VEBTree<N>::splitNumber(const unsigned int i) {
    return {(i >> (N/2)), (i & ((1 << (N/2)) - 1))};
}

template <unsigned int N>
constexpr unsigned int VEBTree<N>::rebuildNumber(const unsigned int high, const unsigned int low) {
    return (high << (N/2)) | low;
}

template <>
size_t VEBTree<BASE_N>::size() const {
    return sizeof(*this) + sizeof(BitSet);
}

template <unsigned int N>
size_t VEBTree<N>::size() const {
    return sizeof(*this) + std::get<Recurs>(v).size();
}

template <>
std::optional<unsigned int> VEBTree<BASE_N>::min() const {
    const BitSet& bs = std::get<BitSet>(v);
    for (int i = 0; i < POW_BASE_N_2; ++i) {
        if (bs[i]) return i;
    }

    return std::nullopt;
}

template <unsigned int N>
std::optional<unsigned int> VEBTree<N>::min() const {
    return std::get<Recurs>(v).min;
}

template <>
std::optional<unsigned int> VEBTree<BASE_N>::max() const {
    const BitSet& bs = std::get<BitSet>(v);
    for (int i = POW_BASE_N_2 - 1; i >= 0; --i) {
        if (bs[i]) return i;
    }

    return std::nullopt;
}

template <unsigned int N>
std::optional<unsigned int> VEBTree<N>::max() const {
    return std::get<Recurs>(v).max;
}

template <>
void VEBTree<BASE_N>::insert(const unsigned int i) {
    BitSet& bs = std::get<BitSet>(v);
    bs.set(i);
}

// Recurrence: T(N) = T(N/2) + O(1)
// O(log N) time complexity
template <unsigned int N>
void VEBTree<N>::insert(const unsigned int i) {
    Recurs& rs = std::get<Recurs>(v);

    if (!rs.max || i > *(rs.max)) rs.max = i;

    if (!rs.min) {
        rs.min = i;
        return;
    }

    if (i < *(rs.min)) {
        const unsigned int prevMin = *(rs.min);
        rs.min = i;
        insert(prevMin);
        return;
    }

    const auto [high, low] = splitNumber(i);

    if (!rs.hasChild(high)) {
        // high'th child doesn't exist -> high doesn't exist in summary -> insert it in O(N/2) time
        rs.getSummary().insert(high);
    }

    // If the high'th child was just created, this insertion will take O(1) time
    // Otherwise, O(N/2) time
    rs.getChild(high).insert(low);
}

template <>
bool VEBTree<BASE_N>::contains(const unsigned int i) const {
    const BitSet& bs = std::get<BitSet>(v);
    return bs[i];
}

template <unsigned int N>
bool VEBTree<N>::contains(const unsigned int i) const {
    const Recurs& rs = std::get<Recurs>(v);
    if (rs.min && i == *(rs.min)) return true;
    if (rs.max && i == *(rs.max)) return true;

    const auto [high, low] = splitNumber(i);
    if (!rs.hasChild(high)) return false;
    return rs.getChild(high).contains(low);
}

template <>
void VEBTree<BASE_N>::erase(const unsigned int i) {
    BitSet& bs = std::get<BitSet>(v);
    bs.reset(i);
}

template <unsigned int N>
void VEBTree<N>::erase(const unsigned int i) {
    // const Recurs& rs = std::get<Recurs>(v);

    // const auto [high, low] = splitNumber(i);
    // if (!rs.getSummary().contains(high)) return;
    // rs.getChild(high).erase(low);

    // if (i == rs.min) {
    //     //
    // }
}

template <>
std::optional<unsigned int> VEBTree<BASE_N>::findSuccessor(const unsigned int i) const {
    const BitSet& bs = std::get<BitSet>(v);
    for (int newI = i + 1; newI < POW_BASE_N_2; ++newI) {
        if (bs[newI]) return newI;
    }

    return std::nullopt;
}

template <unsigned int N>
std::optional<unsigned int> VEBTree<N>::findSuccessor(const unsigned int i) const {
    const Recurs& rs = std::get<Recurs>(v);
    if (!rs.max || i >= *(rs.max)) return std::nullopt;
    if (i < *(rs.min)) return rs.min;

    const auto [high, low] = splitNumber(i);
    const VEBTree<N/2>& summary = rs.getSummary();
    if (rs.hasChild(high)) {
        const VEBTree<N/2>& vebt = rs.getChild(high);
        if (low < *vebt.max()) {
            const std::optional<unsigned int> vebtSucc = vebt.findSuccessor(low);
            assert(vebtSucc);
            return rebuildNumber(high, *vebtSucc);
        }
        // if low == *vebt.max(), continue
    }

    // get next child's min
    const std::optional<unsigned int> nextHigh = summary.findSuccessor(high);
    if (nextHigh)
        return rebuildNumber(*nextHigh, *rs.getChild(*nextHigh).min());
    else
        return rs.max;
}

template <>
std::optional<unsigned int> VEBTree<BASE_N>::findPredecessor(const unsigned int i) const {
    if (i == 0) return std::nullopt;

    const BitSet& bs = std::get<BitSet>(v);
    for (int newI = (int)i - 1; newI >= 0; --newI) {
        if (bs[newI]) return newI;
    }

    return std::nullopt;
}

template <unsigned int N>
std::optional<unsigned int> VEBTree<N>::findPredecessor(const unsigned int i) const {
    // std::cout << "N=" << N << ", Pred(" << i << ")\n";
    const Recurs& rs = std::get<Recurs>(v);
    if (!rs.min || i <= *(rs.min)) return std::nullopt;
    if (i > *(rs.max)) return rs.max;

    const auto [high, low] = splitNumber(i);
    // std::cout << "high=" << high << ", low=" << low << '\n';
    const VEBTree<N/2>& summary = rs.getSummary();
    if (rs.hasChild(high)) {
        const VEBTree<N/2>& vebt = rs.getChild(high);
        assert(vebt.min());
        // std::cout << "vebt.min()=" << *(vebt.min()) << '\n';
        if (low > *vebt.min()) {
            const std::optional<unsigned int> vebtPred = vebt.findPredecessor(low);
            assert(vebtPred);
            return rebuildNumber(high, *vebtPred);
        }
        // if low == *vebt.min(), continue
    }

    // get previous child's max
    const std::optional<unsigned int> prevHigh = summary.findPredecessor(high);
    if (prevHigh)
        return rebuildNumber(*prevHigh, *rs.getChild(*prevHigh).max());
    else
        return rs.min;
}

#undef POW_BASE_N_2
#undef BASE_N
