#include "veb_tree.h"

#include <cassert>
#include <iostream>

template <unsigned int N>
void testSplitNumber(const unsigned int i,
                     const unsigned int high,
                     const unsigned int low) {
    const auto [high1, low1] = VEBTree<N>::splitNumber(i);
    assert(high1 == high);
    assert(low1 == low);
}


int main() {
    testSplitNumber<4>(0b00000110, 1, 2);
    testSplitNumber<8>(0b11000110, 0b00001100, 0b00000110);
    testSplitNumber<16>(0b0000000011000110, 0, 0b11000110);
    testSplitNumber<16>(0b1100011000000000, 0b11000110, 0);

    srand(time(0));

    VEBTree<32> vebt32;
    assert(!vebt32.min());
    assert(!vebt32.max());
    assert(!vebt32.contains(123456));
    assert(!vebt32.contains(4));
    assert(!vebt32.findSuccessor(0));
    assert(!vebt32.findSuccessor(123456));
    assert(!vebt32.findPredecessor(0));
    assert(!vebt32.findPredecessor(123456));

    vebt32.insert(123456);
    assert(vebt32.min());
    assert(vebt32.max());
    assert(*(vebt32.min()) == 123456);
    assert(*(vebt32.max()) == 123456);
    assert(vebt32.contains(123456));
    assert(!vebt32.contains(4));
    assert(vebt32.findSuccessor(0));
    assert(*(vebt32.findSuccessor(0)) == 123456);
    assert(!vebt32.findSuccessor(123456));
    assert(!vebt32.findPredecessor(0));
    assert(!vebt32.findPredecessor(123456));
    assert(vebt32.findPredecessor(234567));
    assert(*vebt32.findPredecessor(234567) == 123456);

    vebt32.insert(4);
    assert(vebt32.min());
    assert(vebt32.max());
    assert(*(vebt32.min()) == 4);
    assert(*(vebt32.max()) == 123456);
    assert(vebt32.contains(123456));
    assert(vebt32.contains(4));
    assert(!vebt32.contains(57920));
    assert(vebt32.findSuccessor(0));
    assert(*(vebt32.findSuccessor(0)) == 4);
    assert(vebt32.findSuccessor(4));
    assert(*(vebt32.findSuccessor(4)) == 123456);
    assert(vebt32.findSuccessor(700));
    assert(*(vebt32.findSuccessor(700)) == 123456);
    assert(!vebt32.findSuccessor(123456));
    assert(!vebt32.findPredecessor(0));
    assert(vebt32.findPredecessor(700));
    assert(*(vebt32.findPredecessor(700)) == 4);
    assert(vebt32.findPredecessor(123456));
    assert(*vebt32.findPredecessor(123456) == 4);
    assert(vebt32.findPredecessor(234567));
    assert(*vebt32.findPredecessor(234567) == 123456);

    return 0;
}
