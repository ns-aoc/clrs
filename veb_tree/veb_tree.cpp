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

void basicCreation() {
    VEBTree<32> vebt32;
    assert(!vebt32.min());
    assert(!vebt32.max());
    assert(!vebt32.contains(123456));
    assert(!vebt32.contains(4));
    assert(!vebt32.findSuccessor(0));
    assert(!vebt32.findSuccessor(123456));
    assert(!vebt32.findPredecessor(0));
    assert(!vebt32.findPredecessor(123456));
}

void basicInsert() {
    VEBTree<32> vebt32;
    vebt32.insert(123456);

    assert(vebt32.min());
    assert(vebt32.max());
    assert(*(vebt32.min()) == 123456);
    assert(*(vebt32.max()) == 123456);
    assert(vebt32.contains(123456));
    assert(!vebt32.contains(0));
    assert(vebt32.findSuccessor(0));
    assert(*(vebt32.findSuccessor(0)) == 123456);
    assert(!vebt32.findSuccessor(123456));
    assert(!vebt32.findPredecessor(0));
    assert(!vebt32.findPredecessor(123456));
    assert(vebt32.findPredecessor(234567));
    assert(*vebt32.findPredecessor(234567) == 123456);
}

void insert0() {
    VEBTree<32> vebt32;
    vebt32.insert(123456);
    vebt32.insert(0);

    assert(vebt32.min());
    assert(vebt32.max());
    assert(*(vebt32.min()) == 0);
    assert(*(vebt32.max()) == 123456);
    assert(vebt32.contains(0));
    assert(!vebt32.contains(1));

    assert(vebt32.findSuccessor(0));
    assert(*(vebt32.findSuccessor(0)) == 123456);
    assert(!vebt32.findPredecessor(0));
    assert(vebt32.findPredecessor(1));
    assert(*vebt32.findPredecessor(1) == 0);
    assert(vebt32.findPredecessor(541));
    assert(*vebt32.findPredecessor(541) == 0);
    assert(vebt32.findPredecessor(UINT32_MAX));
    assert(*vebt32.findPredecessor(UINT32_MAX) == 123456);
}

void insert32bitMax() {
    VEBTree<32> vebt32;
    vebt32.insert(123456);
    vebt32.insert(UINT32_MAX);

    assert(vebt32.min());
    assert(vebt32.max());
    assert(*(vebt32.min()) == 123456);
    assert(*(vebt32.max()) == UINT32_MAX);
    assert(vebt32.contains(UINT32_MAX));
    assert(!vebt32.contains(UINT32_MAX - 1));
    assert(!vebt32.contains(0));

    assert(!vebt32.findSuccessor(UINT32_MAX));
    assert(vebt32.findSuccessor(0));
    assert(*(vebt32.findSuccessor(0)) == 123456);
    assert(vebt32.findSuccessor(UINT32_MAX - 1));
    assert(*(vebt32.findSuccessor(UINT32_MAX - 1)) == UINT32_MAX);
    assert(vebt32.findSuccessor(386543));
    assert(*(vebt32.findSuccessor(386543)) == UINT32_MAX);

    assert(vebt32.findPredecessor(UINT32_MAX));
    assert(*(vebt32.findPredecessor(UINT32_MAX)) == 123456);
    assert(!vebt32.findPredecessor(6543));
    assert(!vebt32.findPredecessor(0));
}

void insert5Numbers() {
    VEBTree<32> vebt32;
    vebt32.insert(4);
    vebt32.insert(5436208);
    vebt32.insert(65535);
    vebt32.insert(65536); // 2^16
    vebt32.insert(65537);

    assert(vebt32.min());
    assert(vebt32.max());
    assert(*(vebt32.min()) == 4);
    assert(*(vebt32.max()) == 5436208);
    assert(vebt32.contains(4));
    assert(vebt32.contains(5436208));
    assert(vebt32.contains(65535));
    assert(vebt32.contains(65536));
    assert(vebt32.contains(65537));
    assert(!vebt32.contains(65534));
    assert(!vebt32.contains(65538));
    
    assert(vebt32.findSuccessor(0));
    assert(*(vebt32.findSuccessor(0)) == 4);
    assert(vebt32.findSuccessor(4));
    assert(*(vebt32.findSuccessor(4)) == 65535);
    assert(vebt32.findSuccessor(401));
    assert(*(vebt32.findSuccessor(401)) == 65535);
    assert(vebt32.findSuccessor(65535));
    assert(*(vebt32.findSuccessor(65535)) == 65536);
    assert(vebt32.findSuccessor(65536));
    assert(*(vebt32.findSuccessor(65536)) == 65537);
    assert(vebt32.findSuccessor(65537));
    assert(*(vebt32.findSuccessor(65537)) == 5436208);
    assert(vebt32.findSuccessor(165537));
    assert(*(vebt32.findSuccessor(165537)) == 5436208);
    assert(!vebt32.findSuccessor(5436208));
    assert(!vebt32.findSuccessor(9436207));

    assert(!vebt32.findPredecessor(4));
    assert(vebt32.findPredecessor(401));
    assert(*(vebt32.findPredecessor(401)) == 4);
    assert(vebt32.findPredecessor(65535));
    assert(*(vebt32.findPredecessor(65535)) == 4);
    assert(vebt32.findPredecessor(65536));
    assert(*(vebt32.findPredecessor(65536)) == 65535);
    assert(vebt32.findPredecessor(65537));
    assert(*(vebt32.findPredecessor(65537)) == 65536);
    assert(vebt32.findPredecessor(165537));
    assert(*(vebt32.findPredecessor(165537)) == 65537);
    assert(vebt32.findPredecessor(5436208));
    assert(*(vebt32.findPredecessor(5436208)) == 65537);
    assert(vebt32.findPredecessor(9436207));
    assert(*(vebt32.findPredecessor(9436207)) == 5436208);
}




int main() {
    // srand(time(0));
    testSplitNumber<4>(0b00000110, 1, 2);
    testSplitNumber<8>(0b11000110, 0b00001100, 0b00000110);
    testSplitNumber<16>(0b0000000011000110, 0, 0b11000110);
    testSplitNumber<16>(0b1100011000000000, 0b11000110, 0);

    basicCreation();
    basicInsert();
    insert0();
    insert32bitMax();
    insert5Numbers();

    return 0;
}
