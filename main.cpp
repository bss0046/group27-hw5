#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cassert>

using namespace std;

// required function number 1
// if 2 people are not alive the game ends
bool at_least_two_alive(bool a_alive, bool b_alive, bool c_alive) {
    return (a_alive && b_alive) ||
           (a_alive && c_alive) ||
           (b_alive && c_alive);
}

// testing function 1, required by rubric 
void test_at_least_two_alive() {
    std::cout << "Unit Testing 1: at_least_two_alive\n";

    assert(at_least_two_alive(true, true, true));
    assert(at_least_two_alive(false, true, true));
    assert(at_least_two_alive(true, false, true));
    assert(at_least_two_alive(true, true, false));
    assert(!at_least_two_alive(true, false, false));
    assert(!at_least_two_alive(false, true, false));
    assert(!at_least_two_alive(false, false, true));
    assert(!at_least_two_alive(false, false, false));

    std::cout << "All 8 cases passed.\n";
}

// required function number 4
// charlie never misses, he shoots 3rd
void Charlie_shoots(bool& a_alive, bool& b_alive) {
    if (b_alive) {
        b_alive = false;
    } else {
        a_alive = false;
    }
}

// testing the charlie shoots function (required by rubric)
void test_Charlie_shoots() {
    std::cout << "Unit Testing 4: Charlie_shoots\n";

    // Both opponents are alive. Charlie targets Bob.
    bool a_alive = true;
    bool b_alive = true;
    Charlie_shoots(a_alive, b_alive);
    assert(a_alive && !b_alive);
    std::cout << "Case 1 passed\n";

    // Only Bob is alive.
    a_alive = false;
    b_alive = true;
    Charlie_shoots(a_alive, b_alive);
    assert(!a_alive && !b_alive);
    std::cout << "Case 2 passed\n";

    // Only Aaron is alive.
    a_alive = true;
    b_alive = false;
    Charlie_shoots(a_alive, b_alive);
    assert(!a_alive && !b_alive);
    std::cout << "Case 3 passed\n";
}


// required function number 3
// bob misses 1/2 time, he shoots second
void Bob_shoots(bool& a_alive, bool& c_alive) {
    const bool hit = std::rand() % 2 == 0;

    if (hit) {
        if (c_alive) {
            c_alive = false;
        } else {
            a_alive = false;
        }
    }
}

// testing the bob shoots function (required by rubric)
void test_Bob_shoots() {
    std::cout << "Unit Testing 3: Bob_shoots\n";

    // When both are alive, Bob targets Charlie.
    bool a_alive = true;
    bool c_alive = true;
    Bob_shoots(a_alive, c_alive);
    assert(a_alive);
    std::cout << "Case 1 passed\n";

    // When only Charlie is alive, Aaron stays dead.
    a_alive = false;
    c_alive = true;
    Bob_shoots(a_alive, c_alive);
    assert(!a_alive);
    std::cout << "Case 2 passed\n";

    // When only Aaron is alive, Charlie stays dead.
    a_alive = true;
    c_alive = false;
    Bob_shoots(a_alive, c_alive);
    assert(!c_alive);
    std::cout << "Case 3 passed\n";
}

// aaron strategy number 1 (he doest miss on purpose)
// the 2nd of required functions
// aaron misses 2/3 of times, he shoots first 
void Aaron_shoots1(bool& b_alive, bool& c_alive) {
    const bool hit = std::rand() % 3 == 0;

    if (hit) {
        if (c_alive) {
            c_alive = false;
        } else {
            b_alive = false;
        }
    }
}


// aeron strategy number 2 (if charlie is still alive he misses intentionally)
// the 5th of required functions
void Aaron_shoots2(bool& b_alive, bool& c_alive) {
    if (b_alive && c_alive) {
        return;
    }

    Aaron_shoots1(b_alive, c_alive);
}

// testing the Aaron shoots strategy 1 function (required by rubric)
void test_Aaron_shoots1() {
    std::cout << "Unit Testing 2: Aaron_shoots1\n";

    bool b_alive = true;
    bool c_alive = true;
    Aaron_shoots1(b_alive, c_alive);
    assert(b_alive); // Charlie was the target, so Bob stays alive.

    b_alive = false;
    c_alive = true;
    Aaron_shoots1(b_alive, c_alive);
    assert(!b_alive);

    b_alive = true;
    c_alive = false;
    Aaron_shoots1(b_alive, c_alive);
    assert(!c_alive);

    std::cout << "All 3 cases passed\n";
}

// testing aaron shoots strategy 2 (required by rubric)
void test_Aaron_shoots2() {
    std::cout << "Unit Testing 5: Aaron_shoots2\n";

    bool b_alive = true;
    bool c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(b_alive && c_alive); // The intentional miss leaves both alive.

    b_alive = false;
    c_alive = true;
    Aaron_shoots2(b_alive, c_alive);
    assert(!b_alive);

    b_alive = true;
    c_alive = false;
    Aaron_shoots2(b_alive, c_alive);
    assert(!c_alive);

    std::cout << "All 3 cases passed\n";
}

int main()
{
    // run all 5 test cases to verify functions work (also required by rubric)
    test_at_least_two_alive();
    test_Aaron_shoots1();
    test_Bob_shoots();
    test_Charlie_shoots();
    test_Aaron_shoots2();
    return 0;
}