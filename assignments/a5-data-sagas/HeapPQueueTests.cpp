/*
 * HeapPQueueTests.cpp — tests for Assignment 5 Part Three (HeapPQueue).
 */
#include "HeapPQueue.h"
#include "SimpleTest.h"
#include "vector.h"
using namespace std;

PROVIDED_TEST("A fresh HeapPQueue is empty") {
    HeapPQueue pq;
    EXPECT(pq.isEmpty());
    EXPECT_EQUAL(pq.size(), 0);
}

PROVIDED_TEST("peek/dequeue on an empty queue reports an error") {
    HeapPQueue pq;
    EXPECT_ERROR(pq.peek());
    EXPECT_ERROR(pq.dequeue());
}

PROVIDED_TEST("Elements come out in ascending weight order (handout example)") {
    HeapPQueue pq;
    pq.enqueue({ "Amy",    103 });
    pq.enqueue({ "Ashley", 101 });
    pq.enqueue({ "Anna",   110 });
    pq.enqueue({ "Luna",   161 });
    EXPECT_EQUAL(pq.size(), 4);
    EXPECT_EQUAL(pq.peek().name, "Ashley");   // lowest weight is on top
    EXPECT_EQUAL(pq.dequeue().name, "Ashley");
    EXPECT_EQUAL(pq.dequeue().name, "Amy");
    EXPECT_EQUAL(pq.dequeue().name, "Anna");
    EXPECT_EQUAL(pq.dequeue().name, "Luna");
    EXPECT(pq.isEmpty());
}

PROVIDED_TEST("A newly-added lowest element jumps to the front") {
    HeapPQueue pq;
    pq.enqueue({ "Amy",    103 });
    pq.enqueue({ "Ashley", 101 });
    pq.enqueue({ "Chioma", 103 });
    EXPECT_EQUAL(pq.dequeue().name, "Ashley");
    // Two 103s remain; both must come out before anything heavier.
    DataPoint next = pq.dequeue();
    EXPECT_EQUAL(next.weight, 103);
}

PROVIDED_TEST("enqueue then dequeue sorts a shuffled batch (heapsort)") {
    HeapPQueue pq;
    Vector<int> weights = { 4, 5, 3, 7, 2, 9, 1, 8, 6 };   // handout Q4 data
    for (int w : weights) pq.enqueue({ "n" + to_string(w), w });
    Vector<int> out;
    while (!pq.isEmpty()) out.add(pq.dequeue().weight);
    EXPECT_EQUAL(out, Vector<int>({ 1, 2, 3, 4, 5, 6, 7, 8, 9 }));
}

STUDENT_TEST("Growing past the initial capacity preserves heap order") {
    // Initial capacity is small; push far more to force several grows.
    HeapPQueue pq;
    const int N = 5000;
    for (int i = N; i >= 1; i--) pq.enqueue({ "x", i });   // worst-case insert order
    EXPECT_EQUAL(pq.size(), N);
    for (int i = 1; i <= N; i++) {
        EXPECT_EQUAL(pq.peek().weight, i);
        EXPECT_EQUAL(pq.dequeue().weight, i);
    }
    EXPECT(pq.isEmpty());
}

STUDENT_TEST("Interleaved enqueue/dequeue keeps the minimum correct") {
    HeapPQueue pq;
    pq.enqueue({ "a", 50 });
    pq.enqueue({ "b", 20 });
    EXPECT_EQUAL(pq.peek().weight, 20);
    pq.enqueue({ "c", 30 });
    EXPECT_EQUAL(pq.dequeue().weight, 20);
    EXPECT_EQUAL(pq.peek().weight, 30);
    pq.enqueue({ "d", 10 });
    EXPECT_EQUAL(pq.dequeue().weight, 10);
    EXPECT_EQUAL(pq.dequeue().weight, 30);
    EXPECT_EQUAL(pq.dequeue().weight, 50);
    EXPECT(pq.isEmpty());
}

STUDENT_TEST("n enqueues then n dequeues runs in O(n log n)") {
    for (int n : {50000, 100000, 200000, 400000}) {
        HeapPQueue pq;
        TIME_OPERATION(n, {
            for (int i = 0; i < n; i++) pq.enqueue({ "x", (int)((i * 2654435761u) % 1000003) });
            while (!pq.isEmpty()) pq.dequeue();
        });
        EXPECT(pq.isEmpty());
    }
}
